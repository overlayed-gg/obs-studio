#pragma once

#include <stdint.h>

namespace ogg::rec
{
	enum class VideoPreset
	{
		Fastest,
		Faster,
		Fast,
		Medium,
		Slow,
		Slower,
		Slowest
	};

	enum class VideoTuning
	{
		HighQuality,
		LowLatency,
		UltraLowLatency
	};

	enum class VideoMultipass
	{
		Disabled,
		DualQuarterResolution,
		DualFullResolution
	};

	enum class VideoRateControl
	{
		CBR,
		CQP,
		VBR,
		Lossless
	};

	// What every video codec takes; each picks the first encoder the machine has and ignores what that one lacks.
	// Defaults are OBS's NVENC defaults, also used on the other encoders.
	struct VideoEncoderSettings
	{
		bool m_Lookahead = true;
		bool m_PsychoVisualTuning = true;

		uint32_t m_BFrames = 2u;
		uint32_t m_CQLevel = 20u;

		uint32_t m_Bitrate = 10000u;
		uint32_t m_MaxBitrate = 10000u;

		uint32_t m_KeyFrameIntervalSec = 0u;

		VideoPreset m_Preset = VideoPreset::Slow;
		VideoTuning m_Tuning = VideoTuning::HighQuality;
		VideoMultipass m_Multipass = VideoMultipass::DualQuarterResolution;
		VideoRateControl m_RateControl = VideoRateControl::CBR;
	};
}
