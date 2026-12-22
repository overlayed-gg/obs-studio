#pragma once

#include "Audio/AACEncoder.hpp"
#include "Audio/ALACEncoder.hpp"
#include "Audio/FLACEncoder.hpp"
#include "Audio/OpusEncoder.hpp"
#include "Audio/PCMEncoder.hpp"

#include <variant>

namespace ogg::rec
{
	using AudioEncoder = std::variant<std::monostate, AACEncoder, OpusEncoder, FLACEncoder, ALACEncoder, PCMEncoder>;
}
