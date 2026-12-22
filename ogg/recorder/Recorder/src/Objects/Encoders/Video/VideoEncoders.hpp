#pragma once

#include <Encoders/VideoEncoder.hpp>
#include <OBS/Objects/EncoderVideo.hpp>

namespace ogg
{
	Scoped<obs::EncoderVideo> CreateVideoEncoder(const rec::VideoEncoder& config);

	// Each takes the first encoder this machine has: NVENC, AMF, Quick Sync, then the CPU where OBS has one.
	Scoped<obs::EncoderVideo> CreateH264Encoder(const rec::H264Encoder& config);
	Scoped<obs::EncoderVideo> CreateHEVCEncoder(const rec::HEVCEncoder& config);
	Scoped<obs::EncoderVideo> CreateAV1Encoder(const rec::AV1Encoder& config);
}
