#include "OBS/Objects/Encoder.hpp"

namespace ogg::obs
{
	Encoder::Encoder(core::Encoder encoder) :
		m_Encoder(std::move(encoder))
	{
	}

	bool Encoder::IsValid() const
	{
		return m_Encoder != NULL_OBS_ENCODER;
	}

	bool Encoder::IsInvalid() const
	{
		return !IsValid();
	}

	core::Encoder Encoder::Value() const
	{
		return m_Encoder;
	}

	void Encoder::Unreference() const
	{
		core::UnreferenceEncoder(m_Encoder);
	}
}

namespace ogg
{
	Scoped<obs::Encoder>::Scoped(Scoped&& rhs) noexcept :
		m_Encoder(std::move(rhs.m_Encoder))
	{
		rhs.m_Encoder = obs::Encoder();
	}

	Scoped<obs::Encoder>::~Scoped() noexcept
	{
		Reset();
	}

	const obs::Encoder* Scoped<obs::Encoder>::operator->() const
	{
		return &m_Encoder;
	}

	bool Scoped<obs::Encoder>::IsValid() const
	{
		return m_Encoder.IsValid();
	}

	bool Scoped<obs::Encoder>::IsInvalid() const
	{
		return m_Encoder.IsInvalid();
	}

	bool Scoped<obs::Encoder>::Reset()
	{
		if (m_Encoder.IsInvalid())
		{
			return true;
		}

		m_Encoder.Unreference();
		m_Encoder = obs::Encoder();
		return true;
	}

	const obs::Encoder& Scoped<obs::Encoder>::Value() const
	{
		return m_Encoder;
	}
}
