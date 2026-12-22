#pragma once

#include "Type.hpp"

namespace ogg::obs
{
	class EncoderVideo;
	class EncoderAudio;

	class EncoderType : public Type
	{
	public:
		EncoderType() = default;

	public:
		EncoderType(std::string_view id);

	public:
		EncoderType(EncoderType&& rhs) = default;
		EncoderType(const EncoderType& rhs) = default;

	public:
		~EncoderType() = default;

	public:
		EncoderType& operator=(EncoderType&& rhs) = default;
		EncoderType& operator=(const EncoderType& rhs) = default;

	public:
		Scoped<EncoderVideo> CreateVideoEncoder(const std::string_view& name, const Data& settings) const;
		Scoped<EncoderAudio> CreateAudioEncoder(const std::string_view& name, const Data& settings, size_t mixerIndex) const;
	};
}
