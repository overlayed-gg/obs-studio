#include "OBS/Objects/EncoderVideo.hpp"
#include "OBS/Media/Video.hpp"

namespace ogg::obs
{
	EncoderVideo::EncoderVideo(core::Encoder encoder) :
		Encoder(std::move(encoder))
	{
	}

	void EncoderVideo::SetVideo(const Video& video) const
	{
		core::SetEncoderVideo(Value(), video.Value());
	}
}
