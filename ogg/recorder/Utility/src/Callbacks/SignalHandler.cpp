#include "OBS/Callbacks/SignalHandler.hpp"

#include <utility>

namespace ogg::obs
{
	static void InvokeCallback(void* param, core::Calldata data)
	{
		(*static_cast<const std::function<void()>*>(param))();
	}

	SignalHandler::SignalHandler(core::SignalHandler handler) :
		m_Handler(std::move(handler))
	{
	}

	bool SignalHandler::IsValid() const
	{
		return m_Handler != NULL_SIGNAL_HANDLER;
	}

	bool SignalHandler::IsInvalid() const
	{
		return !IsValid();
	}

	core::SignalHandler SignalHandler::Value() const
	{
		return m_Handler;
	}

	SignalConnection SignalHandler::Connect(std::string signal, std::function<void()> callback) const
	{
		return SignalConnection(*this, std::move(signal), std::move(callback));
	}

	SignalConnection::SignalConnection(SignalHandler handler, std::string signal, std::function<void()> callback) :
		m_Callback(std::make_unique<std::function<void()>>(std::move(callback))),
		m_Handler(std::move(handler)),
		m_Signal(std::move(signal))
	{
		core::ConnectSignalHandler(m_Handler.Value(), m_Signal, &InvokeCallback, m_Callback.get());
	}

	SignalConnection::~SignalConnection() noexcept
	{
		if (m_Callback == nullptr)
		{
			return;
		}

		core::DisconnectSignalHandler(m_Handler.Value(), m_Signal, &InvokeCallback, m_Callback.get()); // drops the connection's reference
	}

	SignalConnection& SignalConnection::operator=(SignalConnection&& rhs) noexcept
	{
		std::swap(m_Signal, rhs.m_Signal);
		std::swap(m_Handler, rhs.m_Handler);
		std::swap(m_Callback, rhs.m_Callback);
		return *this;
	}
}
