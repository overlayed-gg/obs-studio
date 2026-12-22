#include "OBS/Types/OutputType.hpp"
#include "OBS/Objects/Output.hpp"
#include "OBS/Data/Data.hpp"

#include <Logging/Logger.hpp>

namespace ogg::obs
{
	OutputType OBS::RetrieveOutputType(const std::string_view& id) const
	{
		return core::FindOutputType(id);
	}

	OutputType::OutputType(std::string_view id) :
		Type(std::move(id))
	{
	}

	Scoped<Output> OutputType::CreateOutput(const std::string_view& name, const Data& settings) const
	{
		core::Output object = core::CreateOutput(Value(), name, settings.Value());
		if (object == NULL_OBS_OUTPUT)
		{
			LOG_ERROR("Failed to create obs output");
			return Scoped<Output>();
		}

		return Scoped<Output>(object);
	}
}
