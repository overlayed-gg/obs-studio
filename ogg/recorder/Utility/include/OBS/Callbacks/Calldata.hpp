#pragma once

#include "OBS/OBS.hpp"

#include <type_traits>
#include <utility>

namespace ogg::obs
{
	class Calldata
	{
	public:
		Calldata() = default;

	public:
		Calldata(core::Calldata data);

	public:
		Calldata(Calldata&& rhs) = default;
		Calldata(const Calldata& rhs) = default;

	public:
		~Calldata() = default;

	public:
		Calldata& operator=(Calldata&& rhs) = default;
		Calldata& operator=(const Calldata& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		core::Calldata Value() const;

	public:
		std::optional<std::string> GetString(const std::string_view& name) const;

	public:
		void Clear() const;
		void Destroy() const;

	private:
		core::Calldata m_Data = NULL_CALLDATA;
	};
}

namespace ogg
{
	template<>
	class Scoped<obs::Calldata>
	{
	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Calldata>)
		explicit inline Scoped(T&& value) :
			m_Data(std::forward<T>(value))
		{
		}

	public:
		Scoped(Scoped&& rhs) noexcept;
		Scoped(const Scoped& rhs) = delete;

	public:
		~Scoped() noexcept;

	public:
		Scoped& operator=(Scoped&& rhs) = delete;
		Scoped& operator=(const Scoped& rhs) = delete;

	public:
		const obs::Calldata* operator->() const;

	public:
		bool IsInvalid() const;

	public:
		const obs::Calldata& Value() const;

	public:
		bool Reset();

	private:
		obs::Calldata m_Data;
	};
}
