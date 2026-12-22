#pragma once

#include <media-io/video-io.h>

#define NULL_OBS_VIDEO static_cast<ogg::obs::core::Video>(nullptr)

namespace ogg::obs::core
{
	using Video = ::video_t*;

	enum class VideoFormat
	{
		None = ::VIDEO_FORMAT_NONE,

		Format_I420 = ::VIDEO_FORMAT_I420,
		Format_I444 = ::VIDEO_FORMAT_I444,
		Format_I422 = ::VIDEO_FORMAT_I422,
		Format_I40A = ::VIDEO_FORMAT_I40A,
		Format_I42A = ::VIDEO_FORMAT_I42A,
		Format_I010 = ::VIDEO_FORMAT_I010,
		Format_I210 = ::VIDEO_FORMAT_I210,
		Format_I412 = ::VIDEO_FORMAT_I412,

		Format_P010 = ::VIDEO_FORMAT_P010,
		Format_P216 = ::VIDEO_FORMAT_P216,
		Format_P416 = ::VIDEO_FORMAT_P416,

		Format_NV12 = ::VIDEO_FORMAT_NV12,

		Format_YVYU = ::VIDEO_FORMAT_YVYU,
		Format_YUVA = ::VIDEO_FORMAT_YUVA,
		Format_YUY2 = ::VIDEO_FORMAT_YUY2,
		Format_UYVY = ::VIDEO_FORMAT_UYVY,
		Format_AYUV = ::VIDEO_FORMAT_AYUV,
		Format_YA2L = ::VIDEO_FORMAT_YA2L,
		Format_Y800 = ::VIDEO_FORMAT_Y800,

		Format_RGBA = ::VIDEO_FORMAT_RGBA,
		Format_BGRA = ::VIDEO_FORMAT_BGRA,
		Format_BGRX = ::VIDEO_FORMAT_BGRX,
		Format_BGR3 = ::VIDEO_FORMAT_BGR3,

		Format_V210 = ::VIDEO_FORMAT_V210,

		Format_R10L = ::VIDEO_FORMAT_R10L
	};

	enum class VideoColorSpace
	{
		Default = ::VIDEO_CS_DEFAULT,

		Space_601 = ::VIDEO_CS_601,
		Space_709 = ::VIDEO_CS_709,
		Space_SRGB = ::VIDEO_CS_SRGB,
		Space_2100_PQ = ::VIDEO_CS_2100_PQ,
		Space_2100_HLG = ::VIDEO_CS_2100_HLG
	};

	enum class VideoRangeType
	{
		Default = ::VIDEO_RANGE_DEFAULT,
		Partial = ::VIDEO_RANGE_PARTIAL,
		Full = ::VIDEO_RANGE_FULL
	};
}
