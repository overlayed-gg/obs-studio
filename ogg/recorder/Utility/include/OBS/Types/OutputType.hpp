#pragma once

#include "Type.hpp"

namespace ogg::obs
{
	class Output;

	class OutputType : public Type
	{
	public:
		OutputType() = default;

	public:
		OutputType(std::string_view id);

	public:
		OutputType(OutputType&& rhs) = default;
		OutputType(const OutputType& rhs) = default;

	public:
		~OutputType() = default;

	public:
		OutputType& operator=(OutputType&& rhs) = default;
		OutputType& operator=(const OutputType& rhs) = default;

	public:
		Scoped<Output> CreateOutput(const std::string_view& name, const Data& settings) const;
	};
}
