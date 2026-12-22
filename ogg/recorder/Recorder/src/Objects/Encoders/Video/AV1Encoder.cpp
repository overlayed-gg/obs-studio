#include "VideoEncoders.hpp"
#include "VideoEncoderBackends.hpp"

#include <algorithm>

namespace ogg
{
	// Runs on the CPU beside the game. No multipass, tuning, psycho-visual tuning, lookahead, B-frames or max bitrate.
	static void WriteSVTAV1Settings(const obs::Data& settings, const rec::AV1Encoder& config)
	{
		settings.SetValue("cqp", std::max(config.m_CQLevel, 1u));
		settings.SetValue("keyint_sec", config.m_KeyFrameIntervalSec);

		settings.SetValue("bitrate", config.m_Bitrate);

		// SVT-AV1 presets run from 0 (slowest) to 13; the default "slow" is 8, OBS's own default.
		switch (config.m_Preset)
		{
		case rec::VideoPreset::Fastest:
		{
			settings.SetValue("preset", 12u);
		} break;
		case rec::VideoPreset::Faster:
		{
			settings.SetValue("preset", 11u);
		} break;
		case rec::VideoPreset::Fast:
		{
			settings.SetValue("preset", 10u);
		} break;
		case rec::VideoPreset::Medium:
		{
			settings.SetValue("preset", 9u);
		} break;
		case rec::VideoPreset::Slow:
		{
			settings.SetValue("preset", 8u);
		} break;
		case rec::VideoPreset::Slower:
		{
			settings.SetValue("preset", 7u);
		} break;
		case rec::VideoPreset::Slowest:
		{
			settings.SetValue("preset", 6u);
		} break;
		}

		switch (config.m_RateControl)
		{
		case rec::VideoRateControl::CBR:
		case rec::VideoRateControl::Lossless: // refused before the pipeline gets here
		{
			settings.SetValue("rate_control", "CBR");
		} break;
		case rec::VideoRateControl::CQP:
		{
			settings.SetValue("rate_control", "CQP");
		} break;
		case rec::VideoRateControl::VBR:
		{
			settings.SetValue("rate_control", "VBR");
		} break;
		}
	}

	Scoped<obs::EncoderVideo> CreateAV1Encoder(const rec::AV1Encoder& config)
	{
		Scoped nvenc = TryCreateVideoEncoder("obs_nvenc_av1_tex", [&config](const obs::Data& settings)
		{
			WriteNVENCSettings(settings, config);
		});

		if (nvenc.IsValid())
		{
			return nvenc;
		}

		Scoped amf = TryCreateVideoEncoder("av1_texture_amf", [&config](const obs::Data& settings)
		{
			WriteAMFSettings(settings, config, VideoCodec::AV1);
		});

		if (amf.IsValid())
		{
			return amf;
		}

		Scoped qsv = TryCreateVideoEncoder("obs_qsv11_av1", [&config](const obs::Data& settings)
		{
			WriteQSVSettings(settings, config);
		});

		if (qsv.IsValid())
		{
			return qsv;
		}

		return TryCreateVideoEncoder("ffmpeg_svt_av1", [&config](const obs::Data& settings)
		{
			WriteSVTAV1Settings(settings, config);
		});
	}
}
