#pragma once

#include <OBS/Callbacks/SignalHandler.hpp>
#include <OBS/Objects/Source.hpp>

#include <Containers/ReferenceFactory.hpp>

#include <memory>

namespace ogg
{
	class GameCapture
	{
	public:
		class Notifier
		{
		public:
			Notifier() = default;

		public:
			Notifier(Notifier&& rhs) = delete;
			Notifier(const Notifier& rhs) = delete;

		public:
			virtual ~Notifier() = default;

		public:
			Notifier& operator=(Notifier&& rhs) = delete;
			Notifier& operator=(const Notifier& rhs) = delete;

		public:
			virtual void OnSizeChanged(const SizeU& size) = 0;
		};

	public:
		enum class HookRate : uint32_t
		{
			Slow,
			Normal,
			Fast,
			Fastest
		};

		enum class RGB10A2Space
		{
			Space_SRGB,
			Space_2100PQ
		};

	public:
		struct Config
		{
			uint32_t m_Target;

			bool m_CaptureCursor;

			bool m_LimitFramerate;

			bool m_CaptureOverlays;
			bool m_SliCompatiblity;

			bool m_AllowTransparency;
			bool m_PreMultipliedAlpha;

			HookRate m_HookRate;
			RGB10A2Space m_RGB10A2Space;
		};

	public:
		GameCapture() = default;

	public:
		GameCapture(Scoped<obs::Source>&& source, std::unique_ptr<Notifier>&& notifier);

	public:
		GameCapture(GameCapture&& rhs) = delete;
		GameCapture(const GameCapture& rhs) = delete;

	public:
		~GameCapture() noexcept;

	public:
		GameCapture& operator=(GameCapture&& rhs) = delete;
		GameCapture& operator=(const GameCapture& rhs) = delete;

	public:
		static std::unique_ptr<GameCapture> Create(const Config& config, std::unique_ptr<Notifier> notifier); // notifier is called from OBS's video thread

	public:
		const obs::Source& Value() const;

	public:
		void SetAudioMixMask(uint32_t mask) const;

	private:
		void NotifySizeChanged() const;

	private:
		Scoped<obs::Source> m_Source;

	private:
		obs::SignalConnection m_HookedSignal;
		std::unique_ptr<Notifier> m_Notifier;

	private:
		ReferenceFactory<GameCapture> m_Reference = this;
	};
}
