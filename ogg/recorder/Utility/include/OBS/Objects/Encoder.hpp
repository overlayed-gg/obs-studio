#pragma once

#include "OBS/OBS.hpp"

#include <type_traits>
#include <utility>

namespace ogg::obs
{
	class Encoder;
}

namespace ogg::obs::traits
{
	template<typename T>
	concept EncoderType = std::is_base_of_v<Encoder, T>;
}

namespace ogg::obs
{
	class Encoder
	{
	public:
		Encoder() = default;

	public:
		Encoder(core::Encoder encoder);

	public:
		Encoder(Encoder&& rhs) = default;
		Encoder(const Encoder& rhs) = default;

	public:
		~Encoder() = default;

	public:
		Encoder& operator=(Encoder&& rhs) = default;
		Encoder& operator=(const Encoder& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		core::Encoder Value() const;

	public:
		void Unreference() const;

	private:
		core::Encoder m_Encoder = NULL_OBS_ENCODER;
	};
}

namespace ogg
{
	template<>
	class Scoped<obs::Encoder>
	{
	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Encoder>)
		explicit inline Scoped(T&& encoder) :
			m_Encoder(std::forward<T>(encoder))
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
		const obs::Encoder* operator->() const;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		const obs::Encoder& Value() const;

	public:
		bool Reset();

	private:
		obs::Encoder m_Encoder;
	};

	template<obs::traits::EncoderType ObjectT>
	class Scoped<ObjectT> : public Scoped<obs::Encoder>
	{
	private:
		using Super = Scoped<obs::Encoder>;

	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Encoder>)
		explicit inline Scoped(T&& value) noexcept :
			Super(std::forward<T>(value))
		{
		}

	public:
		Scoped(Scoped&& rhs) = default;
		Scoped(const Scoped& rhs) = default;

	public:
		~Scoped() = default;

	public:
		Scoped& operator=(Scoped&& rhs) = default;
		Scoped& operator=(const Scoped& rhs) = default;

	public:
		inline const ObjectT* operator->() const
		{
			return static_cast<const ObjectT*>(Super::operator->());
		}

	public:
		inline const ObjectT& Value() const
		{
			return static_cast<const ObjectT&>(Super::Value());
		}

	private:
		static_assert(sizeof(obs::Encoder) == sizeof(ObjectT), "OBS encoder object is just a wrapper around the Encoder, hence forth it must only contain the Encoder");
	};
}
