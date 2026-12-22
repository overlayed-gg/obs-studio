#include "OBS/Data/Data.hpp"

namespace ogg::obs
{
	Scoped<Data> OBS::CreateData() const
	{
		return Scoped<Data>(core::CreateData());
	}

	Data::Data(core::Data data) :
		m_Data(std::move(data))
	{
	}

	bool Data::IsValid() const
	{
		return m_Data != NULL_OBS_DATA;
	}

	bool Data::IsInvalid() const
	{
		return !IsValid();
	}

	core::Data Data::Value() const
	{
		return m_Data;
	}

	void Data::Unreference() const
	{
		core::UnreferenceData(m_Data);
	}

	void Data::SetValue(const std::string_view& name, bool value) const
	{
		core::SetDataValue(m_Data, name, value);
	}

	void Data::SetValue(const std::string_view& name, int64_t value) const
	{
		core::SetDataValue(m_Data, name, value);
	}

	void Data::SetValue(const std::string_view& name, uint32_t value) const
	{
		SetValue(name, static_cast<int64_t>(value));
	}

	void Data::SetValue(const std::string_view& name, const char* value) const
	{
		SetValue(name, std::string_view(value));
	}

	void Data::SetValue(const std::string_view& name, const std::string_view& value) const
	{
		core::SetDataValue(m_Data, name, value);
	}
}

namespace ogg
{
	Scoped<obs::Data>::~Scoped() noexcept
	{
		Reset();
	}

	const obs::Data* Scoped<obs::Data>::operator->() const
	{
		return &m_Data;
	}

	bool Scoped<obs::Data>::IsInvalid() const
	{
		return m_Data.IsInvalid();
	}

	const obs::Data& Scoped<obs::Data>::Value() const
	{
		return m_Data;
	}

	bool Scoped<obs::Data>::Reset()
	{
		if (m_Data.IsInvalid())
		{
			return true;
		}

		m_Data.Unreference();
		m_Data = obs::Data();
		return true;
	}
}
