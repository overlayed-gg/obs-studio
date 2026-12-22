#pragma once

#include "OBS/OBS.hpp"

#include <functional>
#include <memory>
#include <string>

namespace ogg::obs
{
	class SignalConnection;

	class SignalHandler
	{
	public:
		SignalHandler() = default;

	public:
		SignalHandler(core::SignalHandler handler);

	public:
		SignalHandler(SignalHandler&& rhs) = default;
		SignalHandler(const SignalHandler& rhs) = default;

	public:
		~SignalHandler() = default;

	public:
		SignalHandler& operator=(SignalHandler&& rhs) = default;
		SignalHandler& operator=(const SignalHandler& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		core::SignalHandler Value() const;

	public:
		SignalConnection Connect(std::string signal, std::function<void()> callback) const; // called from OBS's threads

	private:
		core::SignalHandler m_Handler = NULL_SIGNAL_HANDLER;
	};

	// Disconnects when destroyed.
	class SignalConnection
	{
	public:
		SignalConnection() = default;

	public:
		SignalConnection(SignalHandler handler, std::string signal, std::function<void()> callback);

	public:
		SignalConnection(SignalConnection&& rhs) = default;
		SignalConnection(const SignalConnection& rhs) = delete;

	public:
		~SignalConnection() noexcept;

	public:
		SignalConnection& operator=(SignalConnection&& rhs) noexcept;
		SignalConnection& operator=(const SignalConnection& rhs) = delete;

	private:
		std::string m_Signal;

	private:
		SignalHandler m_Handler; // kept alive by the connection's own reference (signal_handler_connect_ref)
		std::unique_ptr<std::function<void()>> m_Callback; // libobs holds its address, null when not connected
	};
}
