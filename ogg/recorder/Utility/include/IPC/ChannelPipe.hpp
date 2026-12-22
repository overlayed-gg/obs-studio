#pragma once

#include "Containers/ReferenceFactory.hpp"

#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <stdint.h>

namespace ogg
{
	class PacketReceiver
	{
	public:
		PacketReceiver() = default;

	public:
		PacketReceiver(PacketReceiver&& rhs) = delete;
		PacketReceiver(const PacketReceiver& rhs) = delete;

	public:
		virtual ~PacketReceiver() = default;

	public:
		PacketReceiver& operator=(PacketReceiver&& rhs) = delete;
		PacketReceiver& operator=(const PacketReceiver& rhs) = delete;

	public:
		virtual void Execute(const std::span<const uint8_t>& packet) = 0;
	};

	// The connecting end of overlayed-native's ChannelPipeFactory: one named pipe carrying many channels, all created by
	// the other side. Used only on the thread that created it, whose alertable waits (ThreadQueue::Run) run its reads.
	class ChannelPipe
	{
	private:
		struct Header
		{
			uint32_t m_Time; // steady_clock milliseconds, wrapping
			uint32_t m_Channel; // or a command
			uint32_t m_Data; // the packet's size, a command's channel
		};

		struct ReadOperation;
		struct WriteOperation;

	public:
		ChannelPipe(void*&& pipe);

	public:
		ChannelPipe(ChannelPipe&& rhs) = delete;
		ChannelPipe(const ChannelPipe& rhs) = delete;

	public:
		~ChannelPipe() noexcept;

	public:
		ChannelPipe& operator=(ChannelPipe&& rhs) = delete;
		ChannelPipe& operator=(const ChannelPipe& rhs) = delete;

	public:
		static std::unique_ptr<ChannelPipe> Connect(const std::wstring& name);

	public:
		void Start(); // starts receiving, what was sent before waits in the pipe

	public:
		void ConnectChannel(uint32_t channel, std::unique_ptr<PacketReceiver> receiver); // destroys the receiver once the channel or the pipe closes
		void CloseChannel(uint32_t channel);

	public:
		void SendPacket(uint32_t channel, const std::span<const uint8_t>& packet);

	private:
		void Disconnect();

	private:
		void Read(std::unique_ptr<ReadOperation> operation);
		void CompleteRead(std::unique_ptr<ReadOperation> operation);

	private:
		void CompleteChannelDestroy(uint32_t channel);

	private:
		void Write(uint32_t channel, uint32_t data, const std::span<const uint8_t>& packet);

	private:
		void* m_Pipe = nullptr; // owned handle, null once disconnected

	private:
		std::unordered_set<uint32_t> m_Channels; // open ones
		std::unordered_map<uint32_t, std::unique_ptr<PacketReceiver>> m_Receivers;

	private:
		ReferenceFactory<ChannelPipe> m_Reference = this;
	};
}
