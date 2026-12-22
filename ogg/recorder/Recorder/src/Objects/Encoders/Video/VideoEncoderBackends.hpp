#pragma once

#include <Encoders/Video/VideoEncoderSettings.hpp>
#include <OBS/Objects/EncoderVideo.hpp>
#include <OBS/Data/Data.hpp>

#include <functional>

namespace ogg
{
	enum class VideoCodec
	{
		H264,
		HEVC,
		AV1
	};

	void WriteNVENCSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config);
	void WriteAMFSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config, VideoCodec codec);
	void WriteQSVSettings(const obs::Data& settings, const rec::VideoEncoderSettings& config);

	// Invalid when OBS has no encoder by that id: each hardware one is only registered where its GPU and driver can run
	// it. Creating one doesn't open the hardware, so a failure there (e.g. out of sessions) only shows when the output
	// starts.
	Scoped<obs::EncoderVideo> TryCreateVideoEncoder(const std::string_view& id, const std::function<void(const obs::Data&)>& writeSettings);
}
