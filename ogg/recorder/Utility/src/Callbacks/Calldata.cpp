#include "OBS/Callbacks/Calldata.hpp"

namespace ogg::obs
{
	Scoped<Calldata> OBS::CreateCalldata() const
	{
		return Scoped<Calldata>(core::CreateCalldata());
	}

	Calldata::Calldata(core::Calldata data) :
		m_Data(std::move(data))
	{
	}

	bool Calldata::IsValid() const
	{
		return m_Data != NULL_CALLDATA;
	}

	bool Calldata::IsInvalid() const
	{
		return !IsValid();
	}

	core::Calldata Calldata::Value() const
	{
		return m_Data;
	}

	std::optional<std::string> Calldata::GetString(const std::string_view& name) const
	{
		return core::GetCalldataString(m_Data, name);
	}

	void Calldata::Clear() const
	{
		core::ClearCalldata(m_Data);
	}

	void Calldata::Destroy() const
	{
		core::DestroyCalldata(m_Data);
	}
}

namespace ogg
{
	Scoped<obs::Calldata>::Scoped(Scoped&& rhs) noexcept :
		m_Data(std::move(rhs.m_Data))
	{
		rhs.m_Data = obs::Calldata();
	}

	Scoped<obs::Calldata>::~Scoped() noexcept
	{
		Reset();
	}

	const obs::Calldata* Scoped<obs::Calldata>::operator->() const
	{
		return &m_Data;
	}

	bool Scoped<obs::Calldata>::IsInvalid() const
	{
		return m_Data.IsInvalid();
	}

	const obs::Calldata& Scoped<obs::Calldata>::Value() const
	{
		return m_Data;
	}

	bool Scoped<obs::Calldata>::Reset()
	{
		if (m_Data.IsInvalid())
		{
			return true;
		}

		m_Data.Destroy();
		m_Data = obs::Calldata();
		return true;
	}
}
