#pragma once

#include "OBS/OBS.hpp"

#include <type_traits>
#include <utility>

namespace ogg::obs
{
	class Data
	{
	public:
		Data() = default;

	public:
		Data(core::Data data);

	public:
		Data(Data&& rhs) = default;
		Data(const Data& rhs) = default;

	public:
		~Data() = default;

	public:
		Data& operator=(Data&& rhs) = default;
		Data& operator=(const Data& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		core::Data Value() const;

	public:
		void Unreference() const;

	public:
		void SetValue(const std::string_view& name, bool value) const;

		void SetValue(const std::string_view& name, int64_t value) const;

		void SetValue(const std::string_view& name, uint32_t value) const;

	public:
		void SetValue(const std::string_view& name, const char* value) const;
		void SetValue(const std::string_view& name, const std::string_view& value) const;

	private:
		core::Data m_Data = NULL_OBS_DATA;
	};
}

namespace ogg
{
	template<>
	class Scoped<obs::Data>
	{
	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Data>)
		explicit inline Scoped(T&& value) :
			m_Data(std::forward<T>(value))
		{
		}

	public:
		Scoped(Scoped&& rhs) = delete;
		Scoped(const Scoped& rhs) = delete;

	public:
		~Scoped() noexcept;

	public:
		Scoped& operator=(Scoped&& rhs) = delete;
		Scoped& operator=(const Scoped& rhs) = delete;

	public:
		const obs::Data* operator->() const;

	public:
		bool IsInvalid() const;

	public:
		const obs::Data& Value() const;

	public:
		bool Reset();

	private:
		obs::Data m_Data;
	};
}
