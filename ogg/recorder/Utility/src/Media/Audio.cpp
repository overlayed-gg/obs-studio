#include "OBS/Media/Audio.hpp"

#include <utility>

namespace ogg::obs
{
	Audio OBS::GetMainAudio() const
	{
		return core::GetMainAudio();
	}

	Audio::Audio(core::Audio audio) :
		m_Audio(std::move(audio))
	{
	}

	core::Audio Audio::Value() const
	{
		return m_Audio;
	}
}
