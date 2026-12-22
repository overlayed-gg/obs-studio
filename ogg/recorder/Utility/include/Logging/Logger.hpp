#pragma once

#include <memory>
#include <string_view>

#define SPDLOG_NO_SOURCE_LOC
#define SPDLOG_ACTIVE_LEVEL 0
#define SPDLOG_WCHAR_FILENAMES
#define SPDLOG_DISABLE_DEFAULT_LOGGER

#include <spdlog/spdlog.h>

namespace ogg
{
	// Logs to %APPDATA%\overlayed\logs\<Name>, one file per day.
	class Logger final : public spdlog::logger
	{
	public:
		Logger();

	public:
		Logger(Logger&& rhs) = delete;
		Logger(const Logger& rhs) = delete;

	public:
		~Logger() final = default;

	public:
		Logger& operator=(Logger&& rhs) = delete;
		Logger& operator=(const Logger& rhs) = delete;

	public:
		static std::shared_ptr<spdlog::logger> GetLogger();

	private:
		static const std::wstring_view Name; // defined by the executable
	};
}

#define LOGGER_CALL(level, format, ...) ogg::Logger::GetLogger()->log(level, "[" __FUNCTION__ "] " format __VA_OPT__(,) __VA_ARGS__)

#define LOG_INFO(format, ...) LOGGER_CALL(spdlog::level::info, format __VA_OPT__(,) __VA_ARGS__)
#define LOG_WARN(format, ...) LOGGER_CALL(spdlog::level::warn, format __VA_OPT__(,) __VA_ARGS__)
#define LOG_ERROR(format, ...) LOGGER_CALL(spdlog::level::err, format __VA_OPT__(,) __VA_ARGS__)
