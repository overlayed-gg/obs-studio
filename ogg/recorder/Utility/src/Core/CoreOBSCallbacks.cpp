#include "OBS/Core/OBSCallbacks.hpp"

#include <Helpers/Utility.hpp>

namespace ogg::obs::core
{
	Calldata CreateCalldata()
	{
		Calldata data = ::calldata_create();

		::calldata_init(data);
		return data;
	}

	void ClearCalldata(Calldata data)
	{
		::calldata_clear(data);
	}

	void DestroyCalldata(Calldata data)
	{
		::calldata_destroy(data);
	}

	bool InvokeProcHandler(ProcHandler handler, const std::string_view& name, Calldata params)
	{
		OGG_ASSERT(name.data()[name.size()] == '\0');

		return ::proc_handler_call(handler, name.data(), params);
	}

	void ConnectSignalHandler(SignalHandler handler, const std::string_view& signal, SignalCallbackRoutine* callback, void* param)
	{
		OGG_ASSERT(signal.data()[signal.size()] == '\0');

		::signal_handler_connect_ref(handler, signal.data(), callback, param);
	}

	void DisconnectSignalHandler(SignalHandler handler, const std::string_view& signal, SignalCallbackRoutine* callback, void* param)
	{
		OGG_ASSERT(signal.data()[signal.size()] == '\0');

		::signal_handler_disconnect(handler, signal.data(), callback, param);
	}

	std::optional<std::string> GetCalldataString(Calldata data, const std::string_view& name)
	{
		OGG_ASSERT(name.data()[name.size()] == '\0');

		const char* value;
		if (!calldata_get_string(data, name.data(), &value))
		{
			return std::nullopt;
		}

		if (value == nullptr)
		{
			return std::make_optional<std::string>();
		}

		return std::make_optional<std::string>(value);
	}
}
