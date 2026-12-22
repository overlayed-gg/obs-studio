#pragma once

#include "OBS/OBS.hpp"

namespace ogg::obs
{
	class Audio
	{
	public:
		Audio() = default;

	public:
		Audio(core::Audio audio);

	public:
		Audio(Audio&& rhs) = default;
		Audio(const Audio& rhs) = default;

	public:
		~Audio() = default;

	public:
		Audio& operator=(Audio&& rhs) = default;
		Audio& operator=(const Audio& rhs) = default;

	public:
		core::Audio Value() const;

	private:
		core::Audio m_Audio = NULL_OBS_AUDIO;
	};
}
