#pragma once

#include <OBS/OBS.hpp>

namespace ogg
{
	bool StartupOBS();

	obs::Video GetOBSVideo();
	obs::Audio GetOBSAudio();

	std::optional<obs::AudioInfo> GetOBSAudioSettings();

	bool SetOBSVideoSettings(const obs::VideoInfo& settings);
	bool SetOBSAudioSettings(const obs::AudioInfo& settings);

	void SetOBSOutputSource(uint32_t index, const obs::Source& source);
	void ClearOBSOutputSource(uint32_t index);
}
