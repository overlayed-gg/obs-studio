#include "GameCapture.hpp"

#include <OBS/Types/SourceType.hpp>
#include <OBS/Data/Data.hpp>

#include <spdlog/fmt/fmt.h>

#include <atomic>

namespace ogg
{
	static std::atomic<uint32_t> s_Count = 0;

	GameCapture::GameCapture(Scoped<obs::Source>&& source, std::unique_ptr<Notifier>&& notifier) :
		m_Notifier(std::move(notifier)),
		m_Source(std::move(source))
	{
	}

	GameCapture::~GameCapture() noexcept
	{
		m_Reference.Reset();
	}

	std::unique_ptr<GameCapture> GameCapture::Create(const Config& config, std::unique_ptr<Notifier> notifier)
	{
		const obs::OBS& obs = obs::OBS::GetInstance();

		obs::SourceType type = obs.RetrieveSourceType("game_capture");
		if (type.IsInvalid())
		{
			return nullptr;
		}

		Scoped settings = obs.CreateData();
		if (settings.IsInvalid())
		{
			return nullptr;
		}

		switch (config.m_RGB10A2Space)
		{
		case RGB10A2Space::Space_SRGB:
		{
			settings->SetValue("rgb10a2_space", "srgb");
		} break;
		case RGB10A2Space::Space_2100PQ:
		{
			settings->SetValue("rgb10a2_space", "2100pq");
		} break;
		}

		settings->SetValue("capture_mode", "window");

		settings->SetValue("capture_audio", true);
		settings->SetValue("anti_cheat_hook", true);
		settings->SetValue("capture_cursor", config.m_CaptureCursor);
		settings->SetValue("limit_framerate", config.m_LimitFramerate);
		settings->SetValue("capture_overlays", config.m_CaptureOverlays);
		settings->SetValue("sli_compatibility", config.m_SliCompatiblity);
		settings->SetValue("allow_transparency", config.m_AllowTransparency);
		settings->SetValue("premultiplied_alpha", config.m_PreMultipliedAlpha);

		settings->SetValue("process_id", config.m_Target);
		settings->SetValue("hook_rate", static_cast<uint32_t>(config.m_HookRate));

		std::string name = fmt::format("game_capture_{:X}", s_Count++);

		Scoped source = type.CreateSource(name, settings.Value());
		if (source.IsInvalid())
		{
			return nullptr;
		}

		obs::SignalHandler signal = source->GetSignalHandler();
		if (signal.IsInvalid())
		{
			return nullptr;
		}

		std::unique_ptr object = std::make_unique<GameCapture>(std::move(source), std::move(notifier));

		object->m_HookedSignal = signal.Connect("hooked", [object = object->m_Reference.LockWeak()]()
		{
			StrongRef strong = object.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			strong->NotifySizeChanged();
		});

		return object;
	}

	const obs::Source& GameCapture::Value() const
	{
		return m_Source.Value();
	}

	void GameCapture::SetAudioMixMask(uint32_t mask) const
	{
		m_Source->SetAudioMixers(mask);
	}

	void GameCapture::NotifySizeChanged() const
	{
		m_Notifier->OnSizeChanged(m_Source->GetSize());
	}
}
