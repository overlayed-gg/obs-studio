#include "VideoEncoders.hpp"

namespace ogg
{
	Scoped<obs::EncoderVideo> CreateVideoEncoder(const rec::VideoEncoder& config)
	{
		if (const rec::H264Encoder* h264 = std::get_if<rec::H264Encoder>(&config); h264 != nullptr)
		{
			return CreateH264Encoder(*h264);
		}

		if (const rec::HEVCEncoder* hevc = std::get_if<rec::HEVCEncoder>(&config); hevc != nullptr)
		{
			return CreateHEVCEncoder(*hevc);
		}

		if (const rec::AV1Encoder* av1 = std::get_if<rec::AV1Encoder>(&config); av1 != nullptr)
		{
			return CreateAV1Encoder(*av1);
		}

		return Scoped<obs::EncoderVideo>();
	}
}
