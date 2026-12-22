#include "OBS/Media/Video.hpp"

#include <utility>

namespace ogg::obs
{
	Video OBS::GetMainVideo() const
	{
		return core::GetMainVideo();
	}

	Video::Video(core::Video video) :
		m_Video(std::move(video))
	{
	}

	core::Video Video::Value() const
	{
		return m_Video;
	}
}
