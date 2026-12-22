#include "OBS/Objects/Source.hpp"

#include "OBS/Callbacks/SignalHandler.hpp"

namespace ogg::obs
{
	Source::Source(core::Source source) :
		m_Source(std::move(source))
	{
	}

	bool Source::IsValid() const
	{
		return m_Source != NULL_OBS_SOURCE;
	}

	bool Source::IsInvalid() const
	{
		return !IsValid();
	}

	core::Source Source::Value() const
	{
		return m_Source;
	}

	SizeU Source::GetSize() const
	{
		return core::GetSourceSize(m_Source);
	}

	SignalHandler Source::GetSignalHandler() const
	{
		return core::GetSourceSignalHandler(m_Source);
	}

	void Source::SetAudioMixers(uint32_t mask) const
	{
		core::SetSourceAudioMixers(m_Source, mask);
	}

	void Source::Unreference() const
	{
		core::UnreferenceSource(m_Source);
	}
}

namespace ogg
{
	Scoped<obs::Source>::Scoped(Scoped&& rhs) noexcept :
		m_Source(std::move(rhs.m_Source))
	{
		rhs.m_Source = obs::Source();
	}

	Scoped<obs::Source>::~Scoped() noexcept
	{
		Reset();
	}

	const obs::Source* Scoped<obs::Source>::operator->() const
	{
		return &m_Source;
	}

	bool Scoped<obs::Source>::IsInvalid() const
	{
		return m_Source.IsInvalid();
	}

	bool Scoped<obs::Source>::Reset()
	{
		if (m_Source.IsInvalid())
		{
			return true;
		}

		m_Source.Unreference();
		m_Source = obs::Source();
		return true;
	}

	const obs::Source& Scoped<obs::Source>::Value() const
	{
		return m_Source;
	}
}
