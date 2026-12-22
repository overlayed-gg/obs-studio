#pragma once

#include "Encoder.hpp"

namespace ogg::obs
{
	class Video;

	class EncoderVideo : public Encoder
	{
	public:
		EncoderVideo() = default;

	public:
		EncoderVideo(core::Encoder encoder);

	public:
		EncoderVideo(EncoderVideo&& rhs) = default;
		EncoderVideo(const EncoderVideo& rhs) = default;

	public:
		~EncoderVideo() = default;

	public:
		EncoderVideo& operator=(EncoderVideo&& rhs) = default;
		EncoderVideo& operator=(const EncoderVideo& rhs) = default;

	public:
		void SetVideo(const Video& video) const;
	};
}
