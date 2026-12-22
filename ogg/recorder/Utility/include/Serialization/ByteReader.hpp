#pragma once

#include <algorithm>
#include <span>
#include <string>
#include <type_traits>

#include <stdint.h>

namespace ogg
{
	// Reads the runes' positional format: scalars and enums raw, strings as a uint32 length plus the characters.
	class ByteReader
	{
	public:
		ByteReader(const std::span<const uint8_t>& buffer) :
			m_Remaining(buffer)
		{
		}

	public:
		ByteReader(ByteReader&& rhs) = default;
		ByteReader(const ByteReader& rhs) = default;

	public:
		~ByteReader() = default;

	public:
		ByteReader& operator=(ByteReader&& rhs) = default;
		ByteReader& operator=(const ByteReader& rhs) = default;

	public:
		// Each is false past the end of the data.
		template<typename ValueT> requires(std::is_arithmetic_v<ValueT> || std::is_enum_v<ValueT>)
		bool TryRead(ValueT& value)
		{
			if (m_Remaining.size() < sizeof(ValueT))
			{
				return false;
			}

			std::span bytes = m_Remaining.first(sizeof(ValueT));
			std::copy(bytes.begin(), bytes.end(), reinterpret_cast<uint8_t*>(&value));
			m_Remaining = m_Remaining.subspan(sizeof(ValueT));
			return true;
		}

		bool TryRead(bool& value)
		{
			uint8_t byte = 0;
			if (!TryRead(byte))
			{
				return false;
			}

			value = byte != 0;
			return true;
		}

		bool TryRead(std::string& value)
		{
			uint32_t size = 0;
			if (!TryRead(size))
			{
				return false;
			}

			if (m_Remaining.size() < size)
			{
				return false;
			}

			value.assign(reinterpret_cast<const char*>(m_Remaining.data()), size);
			m_Remaining = m_Remaining.subspan(size);
			return true;
		}

	private:
		std::span<const uint8_t> m_Remaining;
	};
}
