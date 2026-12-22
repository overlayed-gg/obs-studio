#pragma once

#include <Encoders/AudioEncoder.hpp>
#include <OBS/Objects/EncoderAudio.hpp>

namespace ogg
{
	Scoped<obs::EncoderAudio> CreateAudioEncoder(const rec::AudioEncoder& config, size_t mixerIndex);

	Scoped<obs::EncoderAudio> CreateAACEncoder(const rec::AACEncoder& config, size_t mixerIndex);
	Scoped<obs::EncoderAudio> CreateOpusEncoder(const rec::OpusEncoder& config, size_t mixerIndex);
	Scoped<obs::EncoderAudio> CreateFLACEncoder(size_t mixerIndex);
	Scoped<obs::EncoderAudio> CreateALACEncoder(size_t mixerIndex);
	Scoped<obs::EncoderAudio> CreatePCMEncoder(const rec::PCMEncoder& config, size_t mixerIndex);
}
