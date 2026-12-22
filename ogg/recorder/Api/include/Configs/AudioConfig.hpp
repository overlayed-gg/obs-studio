#pragma once

#include <stdint.h>

namespace ogg::rec
{
	enum class SpeakerLayout
	{
		Unknown = 0,
		Mono = 1,
		Stereo = 2,
		Multi_2P1 = 3,
		Multi_4P0 = 4,
		Multi_4P1 = 5,
		Multi_5P1 = 6,
		Multi_7P1 = 8
	};

	struct AudioConfig
	{
		uint32_t m_SamplesPerSecond = 44100u;
		SpeakerLayout m_Layout = SpeakerLayout::Stereo;
	};
}
