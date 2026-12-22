#include "OBS/OBS.hpp"
#include "OBS/Objects/Source.hpp"

#include <Logging/Logger.hpp>

namespace ogg::obs
{
	OBS OBS::s_Instance;

	OBS::~OBS() noexcept
	{
		if (!core::IsInitialized())
		{
			return;
		}

		core::Shutdown();
	}

	const OBS& OBS::GetInstance()
	{
		return s_Instance;
	}

	bool OBS::CreateInstance(const StartupInfo& info, const std::string_view& videoBackendPath)
	{
		if (!core::Startup(info.m_Locale))
		{
			LOG_ERROR("Failed to initialize an obs instance");
			return false;
		}

		int32_t result = core::SetVideoInfo(info.m_VideoInfo, videoBackendPath);
		if (result != OBS_VIDEO_SUCCESS)
		{
			core::Shutdown();

			LOG_ERROR("Failed to set initial video settings [OBS_VIDEO_RESULT: {}]", result);
			return false;
		}

		if (!core::SetAudioInfo(info.m_AudioInfo))
		{
			core::Shutdown();

			LOG_ERROR("Failed to set initial audio settings");
			return false;
		}

		for (const PluginInfo& plugin : info.m_Plugins)
		{
			int32_t loadResult = core::LoadPlugin(plugin.m_LibraryPath, plugin.m_DataPath);
			if (loadResult != MODULE_SUCCESS)
			{
				core::Shutdown();

				LOG_ERROR("Failed to load plugin {} [OBS_MODULE_RESULT: {}]", plugin.m_LibraryPath, loadResult);
				return false;
			}
		}

		core::FinishPluginLoading();
		return true;
	}

	std::optional<AudioInfo> OBS::GetAudioInfo() const
	{
		std::optional info = core::GetAudioInfo();
		if (!info.has_value())
		{
			LOG_ERROR("Failed to get audio settings");
			return std::nullopt;
		}

		return info;
	}

	bool OBS::SetVideoInfo(const VideoInfo& info) const
	{
		int32_t result = core::SetVideoInfo(info);
		if (result != OBS_VIDEO_SUCCESS)
		{
			LOG_ERROR("Failed to set video settings [OBS_VIDEO_RESULT: {}]", result);
			return false;
		}

		return true;
	}

	bool OBS::SetAudioInfo(const AudioInfo& info) const
	{
		if (!core::SetAudioInfo(info))
		{
			LOG_ERROR("Failed to set audio settings");
			return false;
		}

		return true;
	}

	void OBS::ClearOutputSource(uint32_t channel) const
	{
		core::ClearOutputSource(channel);
	}

	void OBS::SetOutputSource(uint32_t channel, const Source& source) const
	{
		core::SetOutputSource(channel, source.Value());
	}
}
