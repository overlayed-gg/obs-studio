#pragma once

#include <stdint.h>

namespace ogg
{
	struct SizeU
	{
		bool operator==(const SizeU& rhs) const = default;

		uint32_t width = 0;
		uint32_t height = 0;
	};
}
