#pragma once

#include "OBS/OBS.hpp"

namespace ogg::obs
{
	class Video
	{
	public:
		Video() = default;

	public:
		Video(core::Video video);

	public:
		Video(Video&& rhs) = default;
		Video(const Video& rhs) = default;

	public:
		~Video() = default;

	public:
		Video& operator=(Video&& rhs) = default;
		Video& operator=(const Video& rhs) = default;

	public:
		core::Video Value() const;

	private:
		core::Video m_Video = NULL_OBS_VIDEO;
	};
}
