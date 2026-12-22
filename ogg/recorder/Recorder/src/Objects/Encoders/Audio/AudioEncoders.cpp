#include "AudioEncoders.hpp"

#include <OBS/Types/EncoderType.hpp>
#include <OBS/Data/Data.hpp>

#include <spdlog/fmt/fmt.h>

#include <atomic>

namespace ogg
{
	static std::atomic<uint32_t> s_Count = 0;

	static Scoped<obs::EncoderAudio> CreateAudioEncoderById(const std::string_view& id, std::optional<uint32_t> bitrate, size_t mixerIndex)
	{
		const obs::OBS& obs = obs::OBS::GetInstance();

		obs::EncoderType type = obs.RetrieveEncoderType(id);
		if (type.IsInvalid())
		{
			return Scoped<obs::EncoderAudio>();
		}

		Scoped settings = obs.CreateData();
		if (settings.IsInvalid())
		{
			return Scoped<obs::EncoderAudio>();
		}

		if (bitrate.has_value())
		{
			settings->SetValue("bitrate", bitrate.value());
		}

		return type.CreateAudioEncoder(fmt::format("{}_{:X}", id, s_Count++), settings.Value(), mixerIndex);
	}

	Scoped<obs::EncoderAudio> CreateAACEncoder(const rec::AACEncoder& config, size_t mixerIndex)
	{
		return CreateAudioEncoderById("ffmpeg_aac", config.m_Bitrate, mixerIndex);
	}

	Scoped<obs::EncoderAudio> CreateOpusEncoder(const rec::OpusEncoder& config, size_t mixerIndex)
	{
		return CreateAudioEncoderById("ffmpeg_opus", config.m_Bitrate, mixerIndex);
	}

	Scoped<obs::EncoderAudio> CreateFLACEncoder(size_t mixerIndex)
	{
		return CreateAudioEncoderById("ffmpeg_flac", std::nullopt, mixerIndex);
	}

	Scoped<obs::EncoderAudio> CreateALACEncoder(size_t mixerIndex)
	{
		return CreateAudioEncoderById("ffmpeg_alac", std::nullopt, mixerIndex);
	}

	Scoped<obs::EncoderAudio> CreatePCMEncoder(const rec::PCMEncoder& config, size_t mixerIndex)
	{
		switch (config.m_Format)
		{
		case rec::PCMFormat::S16:
		{
			return CreateAudioEncoderById("ffmpeg_pcm_s16le", std::nullopt, mixerIndex);
		}
		case rec::PCMFormat::S24:
		{
			return CreateAudioEncoderById("ffmpeg_pcm_s24le", std::nullopt, mixerIndex);
		}
		case rec::PCMFormat::F32:
		{
			return CreateAudioEncoderById("ffmpeg_pcm_f32le", std::nullopt, mixerIndex);
		}
		}

		return Scoped<obs::EncoderAudio>();
	}

	Scoped<obs::EncoderAudio> CreateAudioEncoder(const rec::AudioEncoder& config, size_t mixerIndex)
	{
		if (const rec::AACEncoder* aac = std::get_if<rec::AACEncoder>(&config); aac != nullptr)
		{
			return CreateAACEncoder(*aac, mixerIndex);
		}

		if (const rec::OpusEncoder* opus = std::get_if<rec::OpusEncoder>(&config); opus != nullptr)
		{
			return CreateOpusEncoder(*opus, mixerIndex);
		}

		if (std::holds_alternative<rec::FLACEncoder>(config))
		{
			return CreateFLACEncoder(mixerIndex);
		}

		if (std::holds_alternative<rec::ALACEncoder>(config))
		{
			return CreateALACEncoder(mixerIndex);
		}

		if (const rec::PCMEncoder* pcm = std::get_if<rec::PCMEncoder>(&config); pcm != nullptr)
		{
			return CreatePCMEncoder(*pcm, mixerIndex);
		}

		return Scoped<obs::EncoderAudio>();
	}
}
