#pragma once

#include <string>
#include <stdint.h>

namespace ogg::rec
{
	struct ReplayBuffer
	{
		uint32_t m_MaxTime = 15u;
		uint32_t m_MaxSize = 500u;

		std::string m_Directory;

		std::string m_Format = "%CCYY-%MM-%DD %hh-%mm-%ss";
	};
}
