#pragma once

#include "Video/AV1Encoder.hpp"
#include "Video/H264Encoder.hpp"
#include "Video/HEVCEncoder.hpp"

#include <variant>

namespace ogg::rec
{
	using VideoEncoder = std::variant<std::monostate, H264Encoder, HEVCEncoder, AV1Encoder>;
}
