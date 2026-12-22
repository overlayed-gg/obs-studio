#pragma once

#include <filesystem>
#include <optional>

namespace ogg
{
	class Storage
	{
	public:
		Storage() = delete;

	public:
		static std::filesystem::path LogsPath();
		static std::filesystem::path StoragePath(); // %APPDATA%\overlayed, the temp folder without it, empty without either

	private:
		static std::optional<std::filesystem::path> TempPath();
		static std::optional<std::filesystem::path> AppData();
	};
}
