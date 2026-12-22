#pragma once

#include <callback/calldata.h>
#include <callback/signal.h>
#include <callback/proc.h>

#include <optional>
#include <string>
#include <string_view>

#define NULL_CALLDATA static_cast<ogg::obs::core::Calldata>(nullptr)
#define NULL_PROC_HANDLER static_cast<ogg::obs::core::ProcHandler>(nullptr)
#define NULL_SIGNAL_HANDLER static_cast<ogg::obs::core::SignalHandler>(nullptr)

namespace ogg::obs::core
{
	using Calldata = ::calldata*;
	using ProcHandler = ::proc_handler*;
	using SignalHandler = ::signal_handler_t*;

	using SignalCallbackRoutine = void __stdcall(void* param, Calldata data);

	Calldata CreateCalldata();

	void ClearCalldata(Calldata data);
	void DestroyCalldata(Calldata data);

	void ConnectSignalHandler(SignalHandler handler, const std::string_view& signal, SignalCallbackRoutine* callback, void* param);
	void DisconnectSignalHandler(SignalHandler handler, const std::string_view& signal, SignalCallbackRoutine* callback, void* param);

	bool InvokeProcHandler(ProcHandler handler, const std::string_view& name, Calldata params);

	std::optional<std::string> GetCalldataString(Calldata data, const std::string_view& name);
}
