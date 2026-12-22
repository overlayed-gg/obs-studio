#include "OBS/Types/SourceType.hpp"
#include "OBS/Objects/Source.hpp"
#include "OBS/Data/Data.hpp"

#include <Logging/Logger.hpp>

namespace ogg::obs
{
	SourceType OBS::RetrieveSourceType(const std::string_view& id) const
	{
		return core::FindSourceType(id);
	}

	SourceType::SourceType(std::string_view id) :
		Type(std::move(id))
	{
	}

	Scoped<Source> SourceType::CreateSource(const std::string_view& name, const Data& settings) const
	{
		core::Source object = core::CreateSource(Value(), name, settings.Value());
		if (object == NULL_OBS_SOURCE)
		{
			LOG_ERROR("Failed to create obs source");
			return Scoped<Source>();
		}

		return Scoped<Source>(object);
	}
}
