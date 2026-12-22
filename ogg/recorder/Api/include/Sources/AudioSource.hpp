#pragma once

#include "Audio/GameAudio.hpp"

#include <variant>

namespace ogg::rec
{
	using AudioSource = std::variant<std::monostate, GameAudio>;
}
