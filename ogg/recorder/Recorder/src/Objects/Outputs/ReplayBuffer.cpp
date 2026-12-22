#include "ReplayBuffer.hpp"

#include <OBS/Objects/EncoderAudio.hpp>
#include <OBS/Objects/EncoderVideo.hpp>
#include <OBS/Objects/Output.hpp>

#include <OBS/Callbacks/ProcHandler.hpp>
#include <OBS/Types/OutputType.hpp>

#include <OBS/Data/Data.hpp>

#include <spdlog/fmt/fmt.h>

#include <atomic>

namespace ogg
{
	static std::atomic<uint32_t> s_Count = 0;

	ReplayBuffer::ReplayBuffer(Scoped<obs::Output>&& output, Scoped<obs::Calldata>&& calldata, std::unique_ptr<Notifier>&& notifier) :
		m_Calldata(std::move(calldata)),
		m_Notifier(std::move(notifier)),
		m_Output(std::move(output))
	{
	}

	ReplayBuffer::~ReplayBuffer() noexcept
	{
		m_Reference.Reset();
	}

	std::unique_ptr<ReplayBuffer> ReplayBuffer::Create(const rec::ReplayBuffer& config, Container container, std::unique_ptr<Notifier> notifier)
	{
		const obs::OBS& obs = obs::OBS::GetInstance();

		obs::OutputType type = obs.RetrieveOutputType("replay_buffer");
		if (type.IsInvalid())
		{
			return nullptr;
		}

		Scoped calldata = obs.CreateCalldata();
		if (calldata.IsInvalid())
		{
			return nullptr;
		}

		Scoped settings = obs.CreateData();
		if (settings.IsInvalid())
		{
			return nullptr;
		}

		settings->SetValue("directory", config.m_Directory); // obs-ffmpeg appends the separator
		settings->SetValue("format", config.m_Format);

		switch (container)
		{
		case Container::MP4:
		{
			settings->SetValue("extension", "mp4");
		} break;
		case Container::MKV:
		{
			settings->SetValue("extension", "mkv");
		} break;
		}

		settings->SetValue("max_size_mb", config.m_MaxSize);
		settings->SetValue("max_time_sec", config.m_MaxTime);

		Scoped output = type.CreateOutput(fmt::format("replay_buffer_{:X}", s_Count++), settings.Value());
		if (output.IsInvalid())
		{
			return nullptr;
		}

		obs::SignalHandler signal = output->GetSignalHandler();
		if (signal.IsInvalid())
		{
			return nullptr;
		}

		std::unique_ptr object = std::make_unique<ReplayBuffer>(std::move(output), std::move(calldata), std::move(notifier));

		object->m_StoppedSignal = signal.Connect("deactivate", [object = object->m_Reference.LockWeak()]()
		{
			StrongRef strong = object.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			strong->NotifyStopped();
		});

		object->m_SavedSignal = signal.Connect("saved", [object = object->m_Reference.LockWeak()]()
		{
			StrongRef strong = object.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			strong->NotifySaved();
		});

		return object;
	}

	bool ReplayBuffer::IsActive() const
	{
		return m_Output->IsActive();
	}

	obs::EncoderVideo ReplayBuffer::GetVideoEncoder() const
	{
		return m_Output->GetVideoEncoder(0);
	}

	obs::EncoderAudio ReplayBuffer::GetAudioEncoder(size_t index) const
	{
		return m_Output->GetAudioEncoder(index);
	}

	void ReplayBuffer::SetVideoEncoder(const obs::EncoderVideo& encoder) const
	{
		m_Output->SetVideoEncoder(0, encoder);
	}

	void ReplayBuffer::SetAudioEncoder(const obs::EncoderAudio& encoder, size_t index) const
	{
		m_Output->SetAudioEncoder(index, encoder);
	}

	bool ReplayBuffer::Save() const
	{
		obs::ProcHandler handler = m_Output->GetProcHandler();
		if (handler.IsInvalid())
		{
			return false;
		}

		return handler.Invoke("save", m_Calldata.Value());
	}

	bool ReplayBuffer::Start() const
	{
		return m_Output->Start();
	}

	void ReplayBuffer::Stop() const
	{
		m_Output->Stop();
	}

	void ReplayBuffer::NotifySaved() const
	{
		const obs::OBS& obs = obs::OBS::GetInstance();

		Scoped data = obs.CreateCalldata();
		if (data.IsInvalid())
		{
			return;
		}

		obs::ProcHandler handler = m_Output->GetProcHandler();
		if (handler.IsInvalid())
		{
			return;
		}

		if (!handler.Invoke("get_last_replay", data.Value()))
		{
			return;
		}

		std::optional path = data->GetString("path");
		if (!path.has_value())
		{
			return;
		}

		m_Notifier->OnSaved(std::move(path.value()));
	}

	void ReplayBuffer::NotifyStopped() const
	{
		m_Notifier->OnStopped();
	}
}
