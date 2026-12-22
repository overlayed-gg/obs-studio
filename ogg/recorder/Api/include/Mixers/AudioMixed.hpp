#pragma once

#include "Sources/AudioSource.hpp"

namespace ogg::rec
{
	struct AudioMixed
	{
		uint32_t m_MixMask = 0;
		AudioSource m_Source;
	};
}
