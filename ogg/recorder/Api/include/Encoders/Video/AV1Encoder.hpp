#pragma once

#include "VideoEncoderSettings.hpp"

namespace ogg::rec
{
	// Main profile, 8-bit, like the canvas. No lossless rate control; the CQ level goes up to 63.
	struct AV1Encoder : VideoEncoderSettings
	{
	};
}
