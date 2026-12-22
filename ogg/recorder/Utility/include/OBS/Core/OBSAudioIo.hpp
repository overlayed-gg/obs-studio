#pragma once

#include <media-io/audio-io.h>

#define NULL_OBS_AUDIO static_cast<ogg::obs::core::Audio>(nullptr)

namespace ogg::obs::core
{
	using Audio = ::audio_t*;

	enum class SpeakerLayout
	{
		Unknown = ::SPEAKERS_UNKNOWN,
		Mono = ::SPEAKERS_MONO,
		Stereo = ::SPEAKERS_STEREO,
		Multi_2P1 = ::SPEAKERS_2POINT1,
		Multi_4P0 = ::SPEAKERS_4POINT0,
		Multi_4P1 = ::SPEAKERS_4POINT1,
		Multi_5P1 = ::SPEAKERS_5POINT1,
		Multi_7P1 = ::SPEAKERS_7POINT1
	};
}
