#pragma once

#include "OBS/OBS.hpp"

#include <type_traits>
#include <utility>

namespace ogg::obs
{
	class SignalHandler;

	class Source
	{
	public:
		Source() = default;

	public:
		Source(core::Source source);

	public:
		Source(Source&& rhs) = default;
		Source(const Source& rhs) = default;

	public:
		~Source() = default;

	public:
		Source& operator=(Source&& rhs) = default;
		Source& operator=(const Source& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		core::Source Value() const;

	public:
		SizeU GetSize() const;

	public:
		SignalHandler GetSignalHandler() const;

	public:
		void SetAudioMixers(uint32_t mask) const;

	public:
		void Unreference() const;

	private:
		core::Source m_Source = NULL_OBS_SOURCE;
	};
}

namespace ogg
{
	template<>
	class Scoped<obs::Source>
	{
	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Source>)
		explicit inline Scoped(T&& source) :
			m_Source(std::forward<T>(source))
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
		const obs::Source* operator->() const;

	public:
		bool IsInvalid() const;

	public:
		const obs::Source& Value() const;

	public:
		bool Reset();

	private:
		obs::Source m_Source;
	};
}
