#pragma once

#include "Encoders/AudioEncoder.hpp"
#include "Encoders/VideoEncoder.hpp"

#include "Configs/AudioConfig.hpp"
#include "Configs/VideoConfig.hpp"

#include "Mixers/AudioMixed.hpp"
#include "Mixers/VideoMixed.hpp"

#include "Outputs/Output.hpp"

#include <optional>
#include <string_view>
#include <variant>
#include <vector>

namespace ogg::rec
{
	struct Pipeline
	{
		VideoConfig m_VideoConfig;
		AudioConfig m_AudioConfig;

		VideoMixed m_VideoMix;
		VideoEncoder m_VideoEncoder;

		std::vector<AudioMixed> m_AudioMixes;
		std::vector<AudioEncoder> m_AudioEncoders;

		Output m_Output;
	};

	inline constexpr size_t MaxAudioTracks = 6; // OBS's MAX_AUDIO_MIXES and MAX_OUTPUT_AUDIO_ENCODERS

	inline std::optional<std::string_view> FindVideoSettingsFailure(const VideoEncoderSettings& settings)
	{
		if (settings.m_BFrames > 4u)
		{
			return "video.encoder.bFrames must be from 0 to 4";
		}

		if (settings.m_RateControl == VideoRateControl::CBR ||
			settings.m_RateControl == VideoRateControl::VBR)
		{
			if (settings.m_Bitrate < 1u)
			{
				return "video.encoder.bitrate must be at least 1 with cbr and vbr";
			}
		}

		if (settings.m_RateControl == VideoRateControl::VBR)
		{
			if (settings.m_MaxBitrate < 1u)
			{
				return "video.encoder.maxBitrate must be at least 1 with vbr";
			}
		}

		return std::nullopt;
	}

	inline std::optional<std::string_view> FindVideoEncoderFailure(const VideoEncoder& encoder)
	{
		if (std::holds_alternative<AV1Encoder>(encoder))
		{
			const AV1Encoder& av1 = std::get<AV1Encoder>(encoder);
			if (av1.m_CQLevel > 63u)
			{
				return "video.encoder.cqLevel must be from 0 to 63 with av1";
			}

			if (av1.m_RateControl == VideoRateControl::Lossless)
			{
				return "video.encoder.rateControl must not be lossless with av1";
			}

			return FindVideoSettingsFailure(av1);
		}

		const VideoEncoderSettings* settings = nullptr;
		if (std::holds_alternative<H264Encoder>(encoder))
		{
			settings = &std::get<H264Encoder>(encoder);
		}
		else if (std::holds_alternative<HEVCEncoder>(encoder))
		{
			settings = &std::get<HEVCEncoder>(encoder);
		}
		else
		{
			return std::nullopt;
		}

		if (settings->m_CQLevel > 51u)
		{
			return "video.encoder.cqLevel must be from 0 to 51";
		}

		return FindVideoSettingsFailure(*settings);
	}

	inline std::optional<std::string_view> FindAudioEncoderFailure(const AudioEncoder& encoder)
	{
		if (std::holds_alternative<AACEncoder>(encoder))
		{
			const AACEncoder& aac = std::get<AACEncoder>(encoder);
			if (aac.m_Bitrate < 1u ||
				aac.m_Bitrate > 320u)
			{
				return "audio[].encoder.bitrate must be from 1 to 320 with aac";
			}
		}

		// libopus takes up to 256 kb/s per channel, so this holds on every layout.
		if (std::holds_alternative<OpusEncoder>(encoder))
		{
			const OpusEncoder& opus = std::get<OpusEncoder>(encoder);
			if (opus.m_Bitrate < 6u ||
				opus.m_Bitrate > 256u)
			{
				return "audio[].encoder.bitrate must be from 6 to 256 with opus";
			}
		}

		return std::nullopt;
	}

	// The first value the recorder can't take (OBS crashes on it or refuses it), named as JS writes it.
	inline std::optional<std::string_view> FindPipelineFailure(const Pipeline& pipeline)
	{
		const AudioConfig& audio = pipeline.m_AudioConfig;
		if (audio.m_SamplesPerSecond != 44100u &&
			audio.m_SamplesPerSecond != 48000u)
		{
			return "audioConfig.samplesPerSecond must be 44100 or 48000";
		}

		const VideoConfig& video = pipeline.m_VideoConfig;
		if (video.m_Framerate < 1u ||
			video.m_Framerate > 240u)
		{
			return "videoConfig.framerate must be from 1 to 240";
		}

		if (video.m_Resolution.has_value())
		{
			// OBS's OBS_SIZE_MIN and OBS_SIZE_MAX
			const SizeU& resolution = video.m_Resolution.value();
			if (resolution.width < 2u ||
				resolution.height < 2u ||
				resolution.width > 32768u ||
				resolution.height > 32768u)
			{
				return "videoConfig.resolution must be from 2 to 32768 on each side";
			}
		}

		std::optional videoFailure = FindVideoEncoderFailure(pipeline.m_VideoEncoder);
		if (videoFailure.has_value())
		{
			return videoFailure;
		}

		// one encoder per track with sources
		if (pipeline.m_AudioEncoders.empty() ||
			pipeline.m_AudioEncoders.size() > MaxAudioTracks)
		{
			return "audio must have from 1 to 6 tracks with sources";
		}

		for (const AudioEncoder& encoder : pipeline.m_AudioEncoders)
		{
			std::optional audioFailure = FindAudioEncoderFailure(encoder);
			if (audioFailure.has_value())
			{
				return audioFailure;
			}
		}

		if (std::holds_alternative<ReplayBuffer>(pipeline.m_Output))
		{
			const ReplayBuffer& replay = std::get<ReplayBuffer>(pipeline.m_Output);
			if (replay.m_Directory.empty())
			{
				return "output.directory must not be empty";
			}

			if (replay.m_MaxTime < 1u)
			{
				return "output.maxTime must be at least 1";
			}
		}

		return std::nullopt;
	}
}
