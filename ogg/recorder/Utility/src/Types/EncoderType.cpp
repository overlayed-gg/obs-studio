#include "OBS/Types/EncoderType.hpp"
#include "OBS/Objects/EncoderVideo.hpp"
#include "OBS/Objects/EncoderAudio.hpp"
#include "OBS/Data/Data.hpp"

#include <Logging/Logger.hpp>

namespace ogg::obs
{
	EncoderType OBS::RetrieveEncoderType(const std::string_view& id) const
	{
		return core::FindEncoderType(id);
	}

	EncoderType::EncoderType(std::string_view id) :
		Type(std::move(id))
	{
	}

	Scoped<EncoderVideo> EncoderType::CreateVideoEncoder(const std::string_view& name, const Data& settings) const
	{
		core::Encoder object = core::CreateVideoEncoder(Value(), name, settings.Value());
		if (object == NULL_OBS_ENCODER)
		{
			LOG_ERROR("Failed to create obs video encoder");
			return Scoped<EncoderVideo>();
		}

		return Scoped<EncoderVideo>(object);
	}

	Scoped<EncoderAudio> EncoderType::CreateAudioEncoder(const std::string_view& name, const Data& settings, size_t mixerIndex) const
	{
		core::Encoder object = core::CreateAudioEncoder(Value(), name, settings.Value(), mixerIndex);
		if (object == NULL_OBS_ENCODER)
		{
			LOG_ERROR("Failed to create obs audio encoder");
			return Scoped<EncoderAudio>();
		}

		return Scoped<EncoderAudio>(object);
	}
}
