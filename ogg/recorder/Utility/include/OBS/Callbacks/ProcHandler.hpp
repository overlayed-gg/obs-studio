#pragma once

#include "OBS/OBS.hpp"
#include "Calldata.hpp"

namespace ogg::obs
{
	class ProcHandler
	{
	public:
		ProcHandler() = default;

	public:
		ProcHandler(core::ProcHandler handler);

	public:
		ProcHandler(ProcHandler&& rhs) = default;
		ProcHandler(const ProcHandler& rhs) = default;

	public:
		~ProcHandler() = default;

	public:
		ProcHandler& operator=(ProcHandler&& rhs) = default;
		ProcHandler& operator=(const ProcHandler& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		bool Invoke(const std::string_view& name, const Calldata& data) const;

	private:
		core::ProcHandler m_Handler = NULL_PROC_HANDLER;
	};
}
