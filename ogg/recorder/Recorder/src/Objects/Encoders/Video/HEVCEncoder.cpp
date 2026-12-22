#include "VideoEncoders.hpp"
#include "VideoEncoderBackends.hpp"

namespace ogg
{
	// OBS has no CPU encoder for HEVC, so this fails without one of the GPU encoders.
	Scoped<obs::EncoderVideo> CreateHEVCEncoder(const rec::HEVCEncoder& config)
	{
		Scoped nvenc = TryCreateVideoEncoder("obs_nvenc_hevc_tex", [&config](const obs::Data& settings)
		{
			WriteNVENCSettings(settings, config);
		});

		if (nvenc.IsValid())
		{
			return nvenc;
		}

		Scoped amf = TryCreateVideoEncoder("h265_texture_amf", [&config](const obs::Data& settings)
		{
			WriteAMFSettings(settings, config, VideoCodec::HEVC);
		});

		if (amf.IsValid())
		{
			return amf;
		}

		return TryCreateVideoEncoder("obs_qsv11_hevc", [&config](const obs::Data& settings)
		{
			WriteQSVSettings(settings, config);
		});
	}
}
