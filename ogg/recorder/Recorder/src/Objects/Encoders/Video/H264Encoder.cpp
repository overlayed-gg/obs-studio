#include "VideoEncoders.hpp"
#include "VideoEncoderBackends.hpp"

namespace ogg
{
	// Every H264 encoder takes these names.
	static void WriteProfile(const obs::Data& settings, rec::H264Profile profile)
	{
		switch (profile)
		{
		case rec::H264Profile::High:
		{
			settings.SetValue("profile", "high");
		} break;
		case rec::H264Profile::Main:
		{
			settings.SetValue("profile", "main");
		} break;
		case rec::H264Profile::Baseline:
		{
			settings.SetValue("profile", "baseline");
		} break;
		}
	}

	// Runs on the CPU beside the game. No multipass, tuning, psycho-visual tuning, lookahead or max bitrate (VBR caps at
	// the bitrate); CQP is CRF at the same level.
	static void WriteX264Settings(const obs::Data& settings, const rec::VideoEncoderSettings& config)
	{
		settings.SetValue("crf", config.m_CQLevel);
		settings.SetValue("keyint_sec", config.m_KeyFrameIntervalSec);

		settings.SetValue("bitrate", config.m_Bitrate);

		settings.SetValue("bf", config.m_BFrames);

		// Two steps faster than the hardware presets, so the default "slow" is veryfast, OBS's own x264 default.
		switch (config.m_Preset)
		{
		case rec::VideoPreset::Fastest:
		case rec::VideoPreset::Faster:
		case rec::VideoPreset::Fast:
		{
			settings.SetValue("preset", "ultrafast");
		} break;
		case rec::VideoPreset::Medium:
		{
			settings.SetValue("preset", "superfast");
		} break;
		case rec::VideoPreset::Slow:
		{
			settings.SetValue("preset", "veryfast");
		} break;
		case rec::VideoPreset::Slower:
		{
			settings.SetValue("preset", "faster");
		} break;
		case rec::VideoPreset::Slowest:
		{
			settings.SetValue("preset", "fast");
		} break;
		}

		switch (config.m_RateControl)
		{
		case rec::VideoRateControl::CBR:
		{
			settings.SetValue("rate_control", "CBR");
		} break;
		case rec::VideoRateControl::CQP:
		{
			settings.SetValue("rate_control", "CRF");
		} break;
		case rec::VideoRateControl::VBR:
		{
			settings.SetValue("rate_control", "VBR");
		} break;
		case rec::VideoRateControl::Lossless:
		{
			settings.SetValue("rate_control", "CRF");
			settings.SetValue("crf", 0u);
		} break;
		}
	}

	Scoped<obs::EncoderVideo> CreateH264Encoder(const rec::H264Encoder& config)
	{
		Scoped nvenc = TryCreateVideoEncoder("obs_nvenc_h264_tex", [&config](const obs::Data& settings)
		{
			WriteNVENCSettings(settings, config);
			WriteProfile(settings, config.m_Profile);
		});

		if (nvenc.IsValid())
		{
			return nvenc;
		}

		Scoped amf = TryCreateVideoEncoder("h264_texture_amf", [&config](const obs::Data& settings)
		{
			WriteAMFSettings(settings, config, VideoCodec::H264);
			WriteProfile(settings, config.m_Profile);
		});

		if (amf.IsValid())
		{
			return amf;
		}

		Scoped qsv = TryCreateVideoEncoder("obs_qsv11_v2", [&config](const obs::Data& settings)
		{
			WriteQSVSettings(settings, config);
			WriteProfile(settings, config.m_Profile);
		});

		if (qsv.IsValid())
		{
			return qsv;
		}

		return TryCreateVideoEncoder("obs_x264", [&config](const obs::Data& settings)
		{
			WriteX264Settings(settings, config);
			WriteProfile(settings, config.m_Profile);
		});
	}
}
