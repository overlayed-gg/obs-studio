#pragma once

#include "VideoEncoderSettings.hpp"

namespace ogg::rec
{
	enum class H264Profile
	{
		High,
		Main,
		Baseline
	};

	struct H264Encoder : VideoEncoderSettings
	{
		H264Profile m_Profile = H264Profile::High;
	};
}
