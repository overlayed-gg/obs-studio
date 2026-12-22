#include "Interface.hpp"

#include <OBS/Media/Video.hpp>
#include <OBS/Media/Audio.hpp>

#include <utility>

namespace ogg
{
	bool StartupOBS()
	{
		obs::PluginInfo plugins[] =
		{
			obs::PluginInfo
			{
				.m_DataPath = "../../core/obs-x264/data/",
				.m_LibraryPath = "../../core/obs-x264/obs-x264.dll"
			},
			
			obs::PluginInfo
			{
				.m_DataPath = "../../core/obs-qsv11/data/",
				.m_LibraryPath = "../../core/obs-qsv11/obs-qsv11.dll"
			},
			
			obs::PluginInfo
			{
				.m_DataPath = "../../core/obs-nvenc/data/",
				.m_LibraryPath = "../../core/obs-nvenc/obs-nvenc.dll"
			},

			obs::PluginInfo
			{
				.m_DataPath = "../../core/obs-ffmpeg/data/",
				.m_LibraryPath = "../../core/obs-ffmpeg/obs-ffmpeg.dll"
			},

			obs::PluginInfo
			{
				.m_DataPath = "../../core/win-wasapi/data/",
				.m_LibraryPath = "../../core/win-wasapi/win-wasapi.dll"
			},

			obs::PluginInfo
			{
				.m_DataPath = "../../core/win-capture/data/",
				.m_LibraryPath = "../../core/win-capture/win-capture.dll"
			}
		};

		obs::AudioInfo audio = obs::AudioInfo
		{
			.m_SamplesPerSecond = 44100,
			.m_Layout = obs::SpeakerLayout::Stereo
		};

		obs::VideoInfo video = obs::VideoInfo
		{
			.m_BaseSize = SizeU(1920, 1080),
			.m_OutputSize = SizeU(1920, 1080),

			.m_Adapter = 0,
			.m_GpuConversion = true,

			.m_FpsNumerator = 60,
			.m_FpsDenominator = 1,

			.m_Format = obs::VideoFormat::Format_NV12,
			.m_ScaleType = obs::ScaleType::Bicubic,
			.m_RangeType = obs::VideoRangeType::Partial,
			.m_ColorSpace = obs::VideoColorSpace::Space_709
		};

		obs::StartupInfo info = obs::StartupInfo
		{
			.m_VideoInfo = std::move(video),
			.m_AudioInfo = std::move(audio),

			.m_Locale = "en-us",
			.m_Plugins = plugins
		};

		return obs::OBS::CreateInstance(info, "./libobs-d3d11.dll");
	}

	obs::Video GetOBSVideo()
	{
		return obs::OBS::GetInstance().GetMainVideo();
	}

	obs::Audio GetOBSAudio()
	{
		return obs::OBS::GetInstance().GetMainAudio();
	}

	bool SetOBSVideoSettings(const obs::VideoInfo& settings)
	{
		return obs::OBS::GetInstance().SetVideoInfo(settings);
	}

	std::optional<obs::AudioInfo> GetOBSAudioSettings()
	{
		return obs::OBS::GetInstance().GetAudioInfo();
	}

	bool SetOBSAudioSettings(const obs::AudioInfo& settings)
	{
		return obs::OBS::GetInstance().SetAudioInfo(settings);
	}

	void SetOBSOutputSource(uint32_t index, const obs::Source& source)
	{
		obs::OBS::GetInstance().SetOutputSource(index, source);
	}

	void ClearOBSOutputSource(uint32_t index)
	{
		obs::OBS::GetInstance().ClearOutputSource(index);
	}
}
