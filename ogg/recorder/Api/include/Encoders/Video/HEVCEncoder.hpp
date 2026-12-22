#pragma once

#include "VideoEncoderSettings.hpp"

namespace ogg::rec
{
	// Main profile only: Main 10 needs a 10-bit canvas, and the canvas stays NV12.
	struct HEVCEncoder : VideoEncoderSettings
	{
	};
}
