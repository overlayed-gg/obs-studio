#include "OBS/Objects/Output.hpp"

#include "OBS/Objects/EncoderAudio.hpp"
#include "OBS/Objects/EncoderVideo.hpp"

#include "OBS/Callbacks/ProcHandler.hpp"
#include "OBS/Callbacks/SignalHandler.hpp"

namespace ogg::obs
{
	Output::Output(core::Output output) :
		m_Output(std::move(output))
	{
	}

	bool Output::IsValid() const
	{
		return m_Output != NULL_OBS_OUTPUT;
	}

	bool Output::IsInvalid() const
	{
		return !IsValid();
	}

	bool Output::IsActive() const
	{
		return core::IsOutputActive(m_Output);
	}

	ProcHandler Output::GetProcHandler() const
	{
		return core::GetOutputProcHandler(m_Output);
	}

	SignalHandler Output::GetSignalHandler() const
	{
		return core::GetOutputSignalHandler(m_Output);
	}

	EncoderAudio Output::GetAudioEncoder(size_t index) const
	{
		return core::GetOutputAudioEncoder(m_Output, index);
	}

	EncoderVideo Output::GetVideoEncoder(size_t index) const
	{
		return core::GetOutputVideoEncoder(m_Output, index);
	}

	void Output::SetAudioEncoder(size_t index, const EncoderAudio& encoder) const
	{
		core::SetOutputAudioEncoder(m_Output, index, encoder.Value());
	}

	void Output::SetVideoEncoder(size_t index, const EncoderVideo& encoder) const
	{
		core::SetOutputVideoEncoder(m_Output, index, encoder.Value());
	}

	bool Output::Start() const
	{
		return core::StartOutput(m_Output);
	}

	void Output::Stop() const
	{
		core::StopOutput(m_Output);
	}

	void Output::Unreference() const
	{
		core::UnreferenceOutput(m_Output);
	}
}

namespace ogg
{
	Scoped<obs::Output>::Scoped(Scoped&& rhs) noexcept :
		m_Output(std::move(rhs.m_Output))
	{
		rhs.m_Output = obs::Output();
	}

	Scoped<obs::Output>::~Scoped() noexcept
	{
		Reset();
	}

	const obs::Output* Scoped<obs::Output>::operator->() const
	{
		return &m_Output;
	}

	bool Scoped<obs::Output>::IsInvalid() const
	{
		return m_Output.IsInvalid();
	}

	bool Scoped<obs::Output>::Reset()
	{
		if (m_Output.IsInvalid())
		{
			return true;
		}

		m_Output.Unreference();
		m_Output = obs::Output();
		return true;
	}
}
