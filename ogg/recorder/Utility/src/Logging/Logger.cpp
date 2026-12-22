#include "Logging/Logger.hpp"
#include "Storage/Storage.hpp"

#include <spdlog/sinks/daily_file_sink.h>

#include <string>
#include <utility>

namespace ogg
{
	Logger::Logger() :
		spdlog::logger("logger")
	{
		std::filesystem::path path = Storage::LogsPath() / Name;

		std::shared_ptr sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(path / (std::wstring(Name) + L".log"), 0, 0);
		sink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l]: %v");

		sinks_.push_back(std::move(sink));

		set_level(spdlog::level::trace);
		flush_on(spdlog::level::debug);
	}

	std::shared_ptr<spdlog::logger> Logger::GetLogger()
	{
		std::shared_ptr logger = spdlog::default_logger();
		if (logger == nullptr)
		{
			logger = std::make_shared<Logger>();
			spdlog::set_default_logger(logger);
		}

		return logger;
	}
}
