#include "VideoEncoderBackends.hpp"

#include <Logging/Logger.hpp>

#include <OBS/Types/EncoderType.hpp>

#include <atomic>
#include <algorithm>

namespace ogg
{
	static std::atomic<uint32_t> s_Count = 0;

	// No CQVBR or target quality; the profile is left to the codec.
	void WriteNVENCSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config)
	{
		settings.SetValue("cqp", config.m_CQLevel);
		settings.SetValue("keyint_sec", config.m_KeyFrameIntervalSec);

		settings.SetValue("bitrate", config.m_Bitrate);
		settings.SetValue("max_bitrate", config.m_MaxBitrate);

		settings.SetValue("lookahead", config.m_Lookahead);
		settings.SetValue("adaptive_quantization", config.m_PsychoVisualTuning);

		settings.SetValue("bf", config.m_BFrames);

		switch (config.m_Multipass)
		{
		case rec::VideoMultipass::Disabled:
		{
			settings.SetValue("multipass", "disabled");
		} break;
		case rec::VideoMultipass::DualQuarterResolution:
		{
			settings.SetValue("multipass", "qres");
		} break;
		case rec::VideoMultipass::DualFullResolution:
		{
			settings.SetValue("multipass", "fullres");
		} break;
		}

		switch (config.m_Tuning)
		{
		case rec::VideoTuning::HighQuality:
		{
			settings.SetValue("tune", "hq");
		} break;
		case rec::VideoTuning::LowLatency:
		{
			settings.SetValue("tune", "ll");
		} break;
		case rec::VideoTuning::UltraLowLatency:
		{
			settings.SetValue("tune", "ull");
		} break;
		}

		switch (config.m_Preset)
		{
		case rec::VideoPreset::Fastest:
		{
			settings.SetValue("preset", "p1");
		} break;
		case rec::VideoPreset::Faster:
		{
			settings.SetValue("preset", "p2");
		} break;
		case rec::VideoPreset::Fast:
		{
			settings.SetValue("preset", "p3");
		} break;
		case rec::VideoPreset::Medium:
		{
			settings.SetValue("preset", "p4");
		} break;
		case rec::VideoPreset::Slow:
		{
			settings.SetValue("preset", "p5");
		} break;
		case rec::VideoPreset::Slower:
		{
			settings.SetValue("preset", "p6");
		} break;
		case rec::VideoPreset::Slowest:
		{
			settings.SetValue("preset", "p7");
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
			settings.SetValue("rate_control", "CQP");
		} break;
		case rec::VideoRateControl::VBR:
		{
			settings.SetValue("rate_control", "VBR");
		} break;
		case rec::VideoRateControl::Lossless:
		{
			settings.SetValue("rate_control", "lossless");
		} break;
		}
	}

	// No multipass, tuning, psycho-visual tuning or max bitrate (VBR peaks at 1.5x the bitrate), no lossless mode and
	// no B-frames on HEVC; AV1 has a fourth, slowest preset.
	void WriteAMFSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config, VideoCodec codec)
	{
		settings.SetValue("cqp", config.m_CQLevel);
		settings.SetValue("keyint_sec", config.m_KeyFrameIntervalSec);

		settings.SetValue("bitrate", config.m_Bitrate);

		settings.SetValue("pre_analysis", config.m_Lookahead);

		if (codec != VideoCodec::HEVC)
		{
			settings.SetValue("bf", config.m_BFrames);
		}

		switch (config.m_Preset)
		{
		case rec::VideoPreset::Fastest:
		case rec::VideoPreset::Faster:
		{
			settings.SetValue("preset", "speed");
		} break;
		case rec::VideoPreset::Fast:
		case rec::VideoPreset::Medium:
		{
			settings.SetValue("preset", "balanced");
		} break;
		case rec::VideoPreset::Slow:
		case rec::VideoPreset::Slower:
		{
			settings.SetValue("preset", "quality");
		} break;
		case rec::VideoPreset::Slowest:
		{
			if (codec == VideoCodec::AV1)
			{
				settings.SetValue("preset", "highQuality");
			}
			else
			{
				settings.SetValue("preset", "quality");
			}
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
			settings.SetValue("rate_control", "CQP");
		} break;
		case rec::VideoRateControl::VBR:
		{
			settings.SetValue("rate_control", "VBR");
		} break;
		case rec::VideoRateControl::Lossless:
		{
			settings.SetValue("rate_control", "CQP");
			settings.SetValue("cqp", 0u);
		} break;
		}
	}

	// No multipass or psycho-visual tuning, at most 3 B-frames and no lossless mode; lookahead follows the tuning.
	void WriteQSVSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config)
	{
		settings.SetValue("cqp", std::max(config.m_CQLevel, 1u));
		settings.SetValue("keyint_sec", config.m_KeyFrameIntervalSec);

		settings.SetValue("bitrate", config.m_Bitrate);
		settings.SetValue("max_bitrate", config.m_MaxBitrate);

		settings.SetValue("bframes", std::min(config.m_BFrames, 3u));

		switch (config.m_Tuning)
		{
		case rec::VideoTuning::HighQuality:
		{
			settings.SetValue("latency", "normal");
		} break;
		case rec::VideoTuning::LowLatency:
		{
			settings.SetValue("latency", "low");
		} break;
		case rec::VideoTuning::UltraLowLatency:
		{
			settings.SetValue("latency", "ultra-low");
		} break;
		}

		switch (config.m_Preset)
		{
		case rec::VideoPreset::Fastest:
		{
			settings.SetValue("target_usage", "TU7");
		} break;
		case rec::VideoPreset::Faster:
		{
			settings.SetValue("target_usage", "TU6");
		} break;
		case rec::VideoPreset::Fast:
		{
			settings.SetValue("target_usage", "TU5");
		} break;
		case rec::VideoPreset::Medium:
		{
			settings.SetValue("target_usage", "TU4");
		} break;
		case rec::VideoPreset::Slow:
		{
			settings.SetValue("target_usage", "TU3");
		} break;
		case rec::VideoPreset::Slower:
		{
			settings.SetValue("target_usage", "TU2");
		} break;
		case rec::VideoPreset::Slowest:
		{
			settings.SetValue("target_usage", "TU1");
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
			settings.SetValue("rate_control", "CQP");
		} break;
		case rec::VideoRateControl::VBR:
		{
			settings.SetValue("rate_control", "VBR");
		} break;
		case rec::VideoRateControl::Lossless:
		{
			settings.SetValue("rate_control", "CQP");
			settings.SetValue("cqp", 1u);
		} break;
		}
	}

	Scoped<obs::EncoderVideo> TryCreateVideoEncoder(const std::string_view& id, const std::function<void(const obs::Data&)>& writeSettings)
	{
		const obs::OBS& obs = obs::OBS::GetInstance();

		obs::EncoderType type = obs.RetrieveEncoderType(id);
		if (type.IsInvalid())
		{
			return Scoped<obs::EncoderVideo>();
		}

		Scoped settings = obs.CreateData();
		if (settings.IsInvalid())
		{
			return Scoped<obs::EncoderVideo>();
		}

		writeSettings(settings.Value());

		Scoped encoder = type.CreateVideoEncoder(fmt::format("{}_{:X}", id, s_Count++), settings.Value());
		if (encoder.IsInvalid())
		{
			LOG_ERROR("Failed to create the {} encoder", id);
			return Scoped<obs::EncoderVideo>();
		}

		LOG_INFO("Encoding video with {}", id);
		return encoder;
	}
}
