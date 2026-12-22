#include "IPC/ChannelPipe.hpp"
#include "Helpers/Utility.hpp"
#include "Logging/Logger.hpp"

#include <Windows.h>

#include <chrono>
#include <utility>

namespace ogg
{
	static constexpr uint32_t CreateChannelCommand = 0x7fffffff;
	static constexpr uint32_t DestroyChannelCommand = 0x7ffffffe;

	// Both own what the system reads or writes, and are freed by their completion, which may come after the pipe is gone.
	struct ChannelPipe::ReadOperation : public OVERLAPPED
	{
		ReadOperation(WeakRef<ChannelPipe> pipe) :
			OVERLAPPED(),
			m_Pipe(std::move(pipe))
		{
		}

		static void __stdcall Complete(DWORD error, DWORD transferred, OVERLAPPED* overlapped)
		{
			std::unique_ptr operation = std::unique_ptr<ReadOperation>(static_cast<ReadOperation*>(overlapped));

			StrongRef pipe = operation->m_Pipe.Lock();
			if (pipe.IsInvalid())
			{
				return;
			}

			if (error != ERROR_SUCCESS)
			{
				pipe->Disconnect();
				return;
			}

			operation->m_Offset += transferred;
			pipe->CompleteRead(std::move(operation));
		}

		WeakRef<ChannelPipe> m_Pipe;

		bool m_IsPacket = false; // otherwise reading the header

		Header m_Header = {};
		std::vector<uint8_t> m_Buffer = std::vector<uint8_t>(sizeof(Header));
		size_t m_Offset = 0;
	};

	struct ChannelPipe::WriteOperation : public OVERLAPPED
	{
		WriteOperation(std::vector<uint8_t> buffer) :
			OVERLAPPED(),
			m_Buffer(std::move(buffer))
		{
		}

		static void __stdcall Complete(DWORD error, DWORD transferred, OVERLAPPED* overlapped)
		{
			std::unique_ptr<WriteOperation>(static_cast<WriteOperation*>(overlapped)).reset(); // a broken pipe fails the read too
		}

		std::vector<uint8_t> m_Buffer;
	};

	ChannelPipe::ChannelPipe(void*&& pipe) :
		m_Pipe(std::exchange(pipe, nullptr))
	{
		OGG_ASSERT(m_Pipe != nullptr);
	}

	ChannelPipe::~ChannelPipe() noexcept
	{
		m_Reference.Reset();
		Disconnect();
	}

	std::unique_ptr<ChannelPipe> ChannelPipe::Connect(const std::wstring& name)
	{
		std::wstring path = L"\\\\.\\pipe\\" + name;

		HANDLE pipe = ::CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
		if (pipe == INVALID_HANDLE_VALUE)
		{
			DWORD error = ::GetLastError(); // the first log replaces it
			LOG_ERROR("Failed to open the pipe [WIN32: {}]", error);
			return nullptr;
		}

		return std::make_unique<ChannelPipe>(std::move(pipe));
	}

	void ChannelPipe::Start()
	{
		Read(std::make_unique<ReadOperation>(m_Reference.LockWeak()));
	}

	void ChannelPipe::ConnectChannel(uint32_t channel, std::unique_ptr<PacketReceiver> receiver)
	{
		if (m_Pipe == nullptr)
		{
			return;
		}

		m_Receivers.insert_or_assign(channel, std::move(receiver));
	}

	void ChannelPipe::CloseChannel(uint32_t channel)
	{
		if (!m_Channels.contains(channel))
		{
			return;
		}

		Write(DestroyChannelCommand, channel, {}); // it's open until the other side answers (CompleteChannelDestroy)
	}

	void ChannelPipe::SendPacket(uint32_t channel, const std::span<const uint8_t>& packet)
	{
		Write(channel, static_cast<uint32_t>(packet.size()), packet);
	}

	void ChannelPipe::Disconnect()
	{
		if (m_Pipe == nullptr)
		{
			return;
		}

		::CancelIoEx(m_Pipe, nullptr);
		::CloseHandle(std::exchange(m_Pipe, nullptr));

		m_Channels.clear();

		std::unordered_map receivers = std::move(m_Receivers); // destroyed last, they may call back in
		m_Receivers.clear();
	}

	void ChannelPipe::Read(std::unique_ptr<ReadOperation> operation)
	{
		if (m_Pipe == nullptr)
		{
			return;
		}

		uint8_t* buffer = operation->m_Buffer.data() + operation->m_Offset;
		DWORD size = static_cast<DWORD>(operation->m_Buffer.size() - operation->m_Offset);
		if (!::ReadFileEx(m_Pipe, buffer, size, operation.get(), &ReadOperation::Complete))
		{
			Disconnect();
			return;
		}

		operation.release(); // Complete frees it
	}

	void ChannelPipe::CompleteRead(std::unique_ptr<ReadOperation> operation)
	{
		if (operation->m_Offset < operation->m_Buffer.size())
		{
			Read(std::move(operation));
			return;
		}

		if (!operation->m_IsPacket)
		{
			Header& header = operation->m_Header;
			std::copy(operation->m_Buffer.begin(), operation->m_Buffer.end(), reinterpret_cast<uint8_t*>(&header));

			if (header.m_Channel == CreateChannelCommand)
			{
				m_Channels.insert(header.m_Data);
			}
			else if (header.m_Channel == DestroyChannelCommand)
			{
				CompleteChannelDestroy(header.m_Data);
			}
			else if (header.m_Data != 0)
			{
				operation->m_IsPacket = true;
				operation->m_Buffer.resize(header.m_Data);
				operation->m_Offset = 0;

				Read(std::move(operation));
				return;
			}
		}
		else
		{
			auto receiver = m_Receivers.find(operation->m_Header.m_Channel);
			if (receiver != m_Receivers.end())
			{
				receiver->second->Execute(operation->m_Buffer);
			}
		}

		Start();
	}

	void ChannelPipe::CompleteChannelDestroy(uint32_t channel)
	{
		// Each side answers a destroy while it has the channel open, so the exchange ends at the one that already closed it.
		if (m_Channels.erase(channel) == 0)
		{
			return;
		}

		Write(DestroyChannelCommand, channel, {});

		auto receiver = m_Receivers.extract(channel); // destroyed out of the map, it may call back in
	}

	void ChannelPipe::Write(uint32_t channel, uint32_t data, const std::span<const uint8_t>& packet)
	{
		if (m_Pipe == nullptr)
		{
			return;
		}

		// the other side compares it with its own clock
		std::chrono::milliseconds time = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch());
		Header header = Header
		{
			.m_Time = static_cast<uint32_t>(time.count()),
			.m_Channel = channel,
			.m_Data = data
		};

		const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&header);

		std::vector<uint8_t> buffer;
		buffer.reserve(sizeof(header) + packet.size());
		buffer.insert(buffer.end(), bytes, bytes + sizeof(header));
		buffer.insert(buffer.end(), packet.begin(), packet.end());

		std::unique_ptr operation = std::make_unique<WriteOperation>(std::move(buffer));
		if (!::WriteFileEx(m_Pipe, operation->m_Buffer.data(), static_cast<DWORD>(operation->m_Buffer.size()), operation.get(), &WriteOperation::Complete))
		{
			DWORD error = ::GetLastError(); // the first log replaces it
			LOG_ERROR("Failed to write to the pipe [WIN32: {}]", error);
			return;
		}

		operation.release(); // Complete frees it
	}
}
