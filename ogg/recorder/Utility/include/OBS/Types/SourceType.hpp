#pragma once

#include "Type.hpp"

namespace ogg::obs
{
	class SourceType : public Type
	{
	public:
		SourceType() = default;

	public:
		SourceType(std::string_view id);

	public:
		SourceType(SourceType&& rhs) = default;
		SourceType(const SourceType& rhs) = default;

	public:
		~SourceType() = default;

	public:
		SourceType& operator=(SourceType&& rhs) = default;
		SourceType& operator=(const SourceType& rhs) = default;

	public:
		Scoped<Source> CreateSource(const std::string_view& name, const Data& settings) const;
	};
}
