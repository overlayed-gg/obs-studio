#include "RecordInterface.hpp"

#include "OBS/Interface.hpp"

#include <Logging/Logger.hpp>

#include <Windows.h>
#include <shellapi.h>

#include <optional>
#include <string>
#include <string_view>

namespace ogg
{
	const std::wstring_view Logger::Name = L"ogg_recorder";
}

namespace ogg
{
	struct Arguments
	{
		std::wstring m_Session; // pipe name
		uint32_t m_Channel = 0; // RecordInterface's
		uint32_t m_Target = 0; // process to capture
	};

	static std::optional<uint32_t> ParseInteger(const std::wstring& value)
	{
		if (value.empty() ||
			value.find_first_not_of(L"0123456789") != std::wstring::npos)
		{
			return std::nullopt;
		}

		errno = 0;
		unsigned long number = std::wcstoul(value.c_str(), nullptr, 10);
		if (errno == ERANGE)
		{
			return std::nullopt;
		}

		return number;
	}

	// <program> -- <session> <channel> <target>
	static std::optional<Arguments> ParseArguments()
	{
		int32_t count = 0;
		wchar_t** values = ::CommandLineToArgvW(::GetCommandLineW(), &count);
		if (values == nullptr)
		{
			return std::nullopt;
		}

		std::vector arguments = std::vector<std::wstring>(values, values + count);
		::LocalFree(values);

		if (arguments.size() != 5 ||
			arguments[1] != L"--")
		{
			return std::nullopt;
		}

		std::optional channel = ParseInteger(arguments[3]);
		if (!channel.has_value())
		{
			return std::nullopt;
		}

		std::optional target = ParseInteger(arguments[4]);
		if (!target.has_value())
		{
			return std::nullopt;
		}

		return Arguments
		{
			.m_Session = std::move(arguments[2]),
			.m_Channel = channel.value(),
			.m_Target = target.value()
		};
	}

	static int32_t Main(const Arguments& arguments)
	{
		std::shared_ptr queue = ThreadQueue::Create();
		if (queue == nullptr)
		{
			return EXIT_FAILURE;
		}

		std::weak_ptr weak = std::weak_ptr(queue);

		if (!StartupOBS())
		{
			return EXIT_FAILURE;
		}

		std::unique_ptr pipe = ChannelPipe::Connect(arguments.m_Session);
		if (pipe == nullptr)
		{
			return EXIT_FAILURE;
		}

		std::unique_ptr recorder = RecordInterface::Create(arguments.m_Target, pipe.get(), std::move(queue));
		if (recorder == nullptr)
		{
			return EXIT_FAILURE;
		}

		pipe->ConnectChannel(arguments.m_Channel, std::move(recorder));
		pipe->Start();

		ThreadQueue::Run(weak); // until the pipe destroys the recorder, the queue's only holder
		return EXIT_SUCCESS;
	}
}

int32_t WinMain(HINSTANCE instance, HINSTANCE previousInstance, char* commandLine, int32_t showCommand)
{
	std::optional arguments = ogg::ParseArguments();
	if (!arguments.has_value())
	{
		LOG_ERROR("Expected -- <session> <channel> <process id>, got \"{}\"", commandLine);
		return EXIT_FAILURE;
	}

	return ogg::Main(arguments.value());
}
