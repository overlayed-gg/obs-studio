#pragma once

#include "OBS/OBS.hpp"

namespace ogg::obs
{
	// A kind of object OBS or one of its plugins registered, invalid when none did by that id.
	class Type
	{
	public:
		Type() = default;

	public:
		Type(std::string_view id);

	public:
		Type(Type&& rhs) = default;
		Type(const Type& rhs) = default;

	public:
		~Type() = default;

	public:
		Type& operator=(Type&& rhs) = default;
		Type& operator=(const Type& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		const std::string_view& Value() const;

	private:
		std::string_view m_Id; // libobs's own, valid until it shuts down
	};
}
