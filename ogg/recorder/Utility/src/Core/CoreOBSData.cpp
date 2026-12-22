#include "OBS/Core/OBSData.hpp"

#include <Helpers/Utility.hpp>

namespace ogg::obs::core
{
	Data CreateData()
	{
		return ::obs_data_create();
	}

	void UnreferenceData(Data data)
	{
		::obs_data_release(data);
	}

	void SetDataValue(Data data, const std::string_view& name, bool value)
	{
		OGG_ASSERT(name.data()[name.size()] == '\0');

		::obs_data_set_bool(data, name.data(), value);
	}

	void SetDataValue(Data data, const std::string_view& name, int64_t value)
	{
		OGG_ASSERT(name.data()[name.size()] == '\0');

		::obs_data_set_int(data, name.data(), value);
	}

	void SetDataValue(Data data, const std::string_view& name, const std::string_view& value)
	{
		OGG_ASSERT(name.data()[name.size()] == '\0');
		OGG_ASSERT(value.data()[value.size()] == '\0');

		::obs_data_set_string(data, name.data(), value.data());
	}
}
