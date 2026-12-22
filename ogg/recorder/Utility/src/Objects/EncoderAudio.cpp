#include "OBS/Objects/EncoderAudio.hpp"
#include "OBS/Media/Audio.hpp"

namespace ogg::obs
{
	EncoderAudio::EncoderAudio(core::Encoder encoder) :
		Encoder(std::move(encoder))
	{
	}

	void EncoderAudio::SetAudio(const Audio& audio) const
	{
		core::SetEncoderAudio(Value(), audio.Value());
	}
}
