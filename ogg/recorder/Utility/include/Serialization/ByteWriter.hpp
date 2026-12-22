#pragma once

#include <span>
#include <string_view>
#include <type_traits>
#include <vector>

#include <stdint.h>

namespace ogg
{
	// Writes what ByteReader reads.
	class ByteWriter
	{
	public:
		ByteWriter() = default;

	public:
		ByteWriter(ByteWriter&& rhs) = default;
		ByteWriter(const ByteWriter& rhs) = default;

	public:
		~ByteWriter() = default;

	public:
		ByteWriter& operator=(ByteWriter&& rhs) = default;
		ByteWriter& operator=(const ByteWriter& rhs) = default;

	public:
		std::span<const uint8_t> GetBytes() const
		{
			return m_Bytes;
		}

	public:
		template<typename ValueT> requires(std::is_arithmetic_v<ValueT> || std::is_enum_v<ValueT>)
		void Write(ValueT value)
		{
			const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&value);
			m_Bytes.insert(m_Bytes.end(), bytes, bytes + sizeof(value));
		}

		void Write(const std::string_view& value)
		{
			Write(static_cast<uint32_t>(value.size()));
			m_Bytes.insert(m_Bytes.end(), value.begin(), value.end());
		}

	private:
		std::vector<uint8_t> m_Bytes;
	};
}
