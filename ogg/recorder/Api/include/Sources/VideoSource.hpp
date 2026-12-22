#pragma once

#include "Video/GameVideo.hpp"

#include <variant>

namespace ogg::rec
{
	using VideoSource = std::variant<std::monostate, GameVideo>;
}
