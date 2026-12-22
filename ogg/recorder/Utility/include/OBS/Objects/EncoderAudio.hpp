#pragma once

#include "Encoder.hpp"

namespace ogg::obs
{
	class Audio;

	class EncoderAudio : public Encoder
	{
	public:
		EncoderAudio() = default;

	public:
		EncoderAudio(core::Encoder encoder);

	public:
		EncoderAudio(EncoderAudio&& rhs) = default;
		EncoderAudio(const EncoderAudio& rhs) = default;

	public:
		~EncoderAudio() = default;

	public:
		EncoderAudio& operator=(EncoderAudio&& rhs) = default;
		EncoderAudio& operator=(const EncoderAudio& rhs) = default;

	public:
		void SetAudio(const Audio& audio) const;
	};
}
