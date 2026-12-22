#pragma once

#include "ReplayBuffer.hpp"

#include <variant>

namespace ogg::rec
{
	using Output = std::variant<std::monostate, ReplayBuffer>;
}
