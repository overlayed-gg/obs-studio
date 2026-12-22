#pragma once

#include <obs-data.h>

#include <string_view>

#define NULL_OBS_DATA static_cast<ogg::obs::core::Data>(nullptr)

namespace ogg::obs::core
{
	using Data = ::obs_data_t*;

	Data CreateData();

	void UnreferenceData(Data data);

	void SetDataValue(Data data, const std::string_view& name, bool value);
	void SetDataValue(Data data, const std::string_view& name, int64_t value);

	void SetDataValue(Data data, const std::string_view& name, const std::string_view& value);
}
