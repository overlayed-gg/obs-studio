#include "Storage/Storage.hpp"

#include <Windows.h>
#include <ShlObj.h>

namespace ogg
{
	std::filesystem::path Storage::LogsPath()
	{
		return StoragePath() / L"logs";
	}

	std::filesystem::path Storage::StoragePath()
	{
		std::optional appData = AppData();
		if (appData.has_value())
		{
			return appData.value() / L"overlayed";
		}

		return TempPath().value_or(std::filesystem::path());
	}

	std::optional<std::filesystem::path> Storage::TempPath()
	{
		wchar_t path[MAX_PATH];
		DWORD length = ::GetTempPathW(MAX_PATH, path);
		if (length == 0 || length > MAX_PATH)
		{
			return std::nullopt;
		}

		return path;
	}

	std::optional<std::filesystem::path> Storage::AppData()
	{
		wchar_t* path = nullptr;
		HRESULT result = ::SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &path);

		std::optional<std::filesystem::path> folder;
		if (SUCCEEDED(result))
		{
			folder = path;
		}

		::CoTaskMemFree(path); // allocated even on failure
		return folder;
	}
}
