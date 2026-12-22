#pragma once

#include <Geometry/Size.hpp>

#include <optional>
#include <stdint.h>

namespace ogg::rec
{
	enum class ScaleType
	{
		Disabled = 0,
		Point = 1,
		Bicubic = 2,
		Bilinear = 3,
		Lanczos = 4,
		Area = 5
	};

	struct VideoConfig
	{
		uint32_t m_Framerate = 60u;
		ScaleType m_ScaleType = ScaleType::Bicubic;

		std::optional<SizeU> m_Resolution;
	};
}
