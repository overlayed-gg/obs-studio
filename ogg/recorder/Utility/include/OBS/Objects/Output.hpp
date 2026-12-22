#pragma once

#include "OBS/OBS.hpp"

#include <type_traits>
#include <utility>

namespace ogg::obs
{
	class ProcHandler;
	class SignalHandler;

	class EncoderVideo;
	class EncoderAudio;

	class Output
	{
	public:
		Output() = default;

	public:
		Output(core::Output output);

	public:
		Output(Output&& rhs) = default;
		Output(const Output& rhs) = default;

	public:
		~Output() = default;

	public:
		Output& operator=(Output&& rhs) = default;
		Output& operator=(const Output& rhs) = default;

	public:
		bool IsValid() const;
		bool IsInvalid() const;

	public:
		bool IsActive() const;

	public:
		ProcHandler GetProcHandler() const;
		SignalHandler GetSignalHandler() const;

	public:
		EncoderAudio GetAudioEncoder(size_t index) const;
		EncoderVideo GetVideoEncoder(size_t index) const;

	public:
		void SetAudioEncoder(size_t index, const EncoderAudio& encoder) const;
		void SetVideoEncoder(size_t index, const EncoderVideo& encoder) const;

	public:
		bool Start() const;
		void Stop() const;

	public:
		void Unreference() const;

	private:
		core::Output m_Output = NULL_OBS_OUTPUT;
	};
}

namespace ogg
{
	template<>
	class Scoped<obs::Output>
	{
	public:
		Scoped() = default;

	public:
		template<typename T> requires(std::is_convertible_v<T, obs::Output>)
		explicit inline Scoped(T&& output) :
			m_Output(std::forward<T>(output))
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
		const obs::Output* operator->() const;

	public:
		bool IsInvalid() const;

	public:
		bool Reset();

	private:
		obs::Output m_Output;
	};
}
