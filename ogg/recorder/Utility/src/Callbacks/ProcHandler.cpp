#include "OBS/Callbacks/ProcHandler.hpp"

namespace ogg::obs
{
	ProcHandler::ProcHandler(core::ProcHandler handler) :
		m_Handler(std::move(handler))
	{
	}

	bool ProcHandler::IsValid() const
	{
		return m_Handler != NULL_PROC_HANDLER;
	}

	bool ProcHandler::IsInvalid() const
	{
		return !IsValid();
	}

	bool ProcHandler::Invoke(const std::string_view& name, const Calldata& data) const
	{
		data.Clear();
		return core::InvokeProcHandler(m_Handler, name, data.Value());
	}
}
