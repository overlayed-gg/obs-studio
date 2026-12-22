#include "OBS/Types/Type.hpp"

#include <utility>

namespace ogg::obs
{
	Type::Type(std::string_view id) :
		m_Id(std::move(id))
	{
	}

	bool Type::IsValid() const
	{
		return !m_Id.empty();
	}

	bool Type::IsInvalid() const
	{
		return !IsValid();
	}

	const std::string_view& Type::Value() const
	{
		return m_Id;
	}
}
