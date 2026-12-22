#include "RecordInterface.hpp"

#include "Objects/Encoders/Audio/AudioEncoders.hpp"
#include "Objects/Encoders/Video/VideoEncoders.hpp"

#include "OBS/Interface.hpp"

#include <Logging/Logger.hpp>
#include <Helpers/Utility.hpp>

#include <Pipelines/PipelineReader.hpp>
#include <Runes/RecordRoutine.hpp>

#include <OBS/Media/Video.hpp>
#include <OBS/Media/Audio.hpp>

namespace ogg
{
	static_assert(static_cast<size_t>(obs::ScaleType::Area) == static_cast<size_t>(rec::ScaleType::Area), "obs::ScaleType should match rec::ScaleType");
	static_assert(static_cast<size_t>(obs::ScaleType::Point) == static_cast<size_t>(rec::ScaleType::Point), "obs::ScaleType should match rec::ScaleType");
	static_assert(static_cast<size_t>(obs::ScaleType::Bicubic) == static_cast<size_t>(rec::ScaleType::Bicubic), "obs::ScaleType should match rec::ScaleType");
	static_assert(static_cast<size_t>(obs::ScaleType::Lanczos) == static_cast<size_t>(rec::ScaleType::Lanczos), "obs::ScaleType should match rec::ScaleType");
	static_assert(static_cast<size_t>(obs::ScaleType::Disabled) == static_cast<size_t>(rec::ScaleType::Disabled), "obs::ScaleType should match rec::ScaleType");
	static_assert(static_cast<size_t>(obs::ScaleType::Bilinear) == static_cast<size_t>(rec::ScaleType::Bilinear), "obs::ScaleType should match rec::ScaleType");

	static_assert(static_cast<size_t>(obs::SpeakerLayout::Mono) == static_cast<size_t>(rec::SpeakerLayout::Mono), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Stereo) == static_cast<size_t>(rec::SpeakerLayout::Stereo), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Unknown) == static_cast<size_t>(rec::SpeakerLayout::Unknown), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Multi_2P1) == static_cast<size_t>(rec::SpeakerLayout::Multi_2P1), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Multi_4P0) == static_cast<size_t>(rec::SpeakerLayout::Multi_4P0), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Multi_4P1) == static_cast<size_t>(rec::SpeakerLayout::Multi_4P1), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Multi_5P1) == static_cast<size_t>(rec::SpeakerLayout::Multi_5P1), "obs::SpeakerLayout should match rec::SpeakerLayout");
	static_assert(static_cast<size_t>(obs::SpeakerLayout::Multi_7P1) == static_cast<size_t>(rec::SpeakerLayout::Multi_7P1), "obs::SpeakerLayout should match rec::SpeakerLayout");
}

namespace ogg
{
	// mp4 holds every codec but PCM, which goes to mkv: mov, the other container taking it, can't hold Opus or FLAC.
	static ReplayBuffer::Container SelectContainer(const std::vector<rec::AudioEncoder>& encoders)
	{
		for (const rec::AudioEncoder& encoder : encoders)
		{
			if (std::holds_alternative<rec::PCMEncoder>(encoder))
			{
				return ReplayBuffer::Container::MKV;
			}
		}

		return ReplayBuffer::Container::MP4;
	}
}

namespace ogg
{
	RecordInterface::GameCaptureNotifier::GameCaptureNotifier(WeakRef<RecordInterface>&& reference, std::shared_ptr<ThreadQueue>&& queue) :
		m_Interface(std::move(reference)),
		m_Queue(std::move(queue))
	{
		OGG_ASSERT(m_Queue != nullptr);
	}

	std::unique_ptr<RecordInterface::GameCaptureNotifier> RecordInterface::GameCaptureNotifier::Create(WeakRef<RecordInterface> reference, std::shared_ptr<ThreadQueue> queue)
	{
		return std::make_unique<GameCaptureNotifier>(std::move(reference), std::move(queue));
	}

	void RecordInterface::GameCaptureNotifier::OnSizeChanged(const SizeU& size)
	{
		m_Queue->DispatchTask([reference = m_Interface, size]()
		{
			StrongRef strong = reference.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			strong->OnSourceSizeChanged(size);
		});
	}

	RecordInterface::ReplayBufferNotifier::ReplayBufferNotifier(WeakRef<RecordInterface>&& reference, std::shared_ptr<ThreadQueue>&& queue) :
		m_Interface(std::move(reference)),
		m_Queue(std::move(queue))
	{
		OGG_ASSERT(m_Queue != nullptr);
	}

	std::unique_ptr<RecordInterface::ReplayBufferNotifier> RecordInterface::ReplayBufferNotifier::Create(WeakRef<RecordInterface> reference, std::shared_ptr<ThreadQueue> queue)
	{
		return std::make_unique<ReplayBufferNotifier>(std::move(reference), std::move(queue));
	}

	void RecordInterface::ReplayBufferNotifier::OnStopped()
	{
		m_Queue->DispatchTask([reference = m_Interface]()
		{
			StrongRef strong = reference.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			strong->OnReplayBufferStopped();
		});
	}

	void RecordInterface::ReplayBufferNotifier::OnSaved(std::string&& path)
	{
		m_Queue->DispatchTask([reference = m_Interface, path = std::move(path)]()
		{
			StrongRef strong = reference.Lock();
			if (strong.IsInvalid())
			{
				return;
			}

			if (strong->m_Notifier == nullptr)
			{
				return;
			}

			strong->m_Notifier->OnSaved(path);
		});
	}

	RecordInterface::RecordInterface(ChannelPipe* pipe, std::shared_ptr<ThreadQueue>&& queue) :
		m_Queue(std::move(queue)),
		m_Pipe(pipe)
	{
		OGG_ASSERT(m_Queue != nullptr);
		OGG_ASSERT(m_Pipe != nullptr);
	}

	RecordInterface::~RecordInterface() noexcept
	{
		m_Reference.Reset();
		ClearOBSOutputSource(0); // the channel's reference would keep the capture alive until obs_shutdown, which destroys it twice
	}

	std::unique_ptr<RecordInterface> RecordInterface::Create(uint32_t target, ChannelPipe* pipe, std::shared_ptr<ThreadQueue> queue)
	{
		GameCapture::Config config = GameCapture::Config
		{
			.m_Target = target,

			.m_CaptureCursor = false,
			.m_LimitFramerate = false,

			.m_CaptureOverlays = false,
			.m_SliCompatiblity = false,

			.m_AllowTransparency = false,
			.m_PreMultipliedAlpha = false,

			.m_HookRate = GameCapture::HookRate::Normal,
			.m_RGB10A2Space = GameCapture::RGB10A2Space::Space_SRGB
		};

		std::unique_ptr object = std::make_unique<RecordInterface>(pipe, std::move(queue));
		std::unique_ptr source = GameCapture::Create(config, GameCaptureNotifier::Create(object->m_Reference.LockWeak(), object->m_Queue));
		if (source == nullptr)
		{
			return nullptr;
		}

		object->m_GameCapture = std::move(source);
		return object;
	}

	void RecordInterface::Execute(const std::span<const uint8_t>& packet)
	{
		ByteReader reader = ByteReader(packet);

		rec::RecordRoutine routine = {};
		if (!reader.TryRead(routine))
		{
			LOG_ERROR("Failed to read a routine, the packet has {} bytes", packet.size());
			return;
		}

		switch (routine)
		{
		case rec::RecordRoutine::SaveClip:
		{
			SaveClip();
		} break;
		case rec::RecordRoutine::BindPipeline:
		{
			rec::Pipeline pipeline;
			if (!rec::TryRead(reader, pipeline))
			{
				LOG_ERROR("Failed to read a pipeline, the packet has {} bytes", packet.size());
				return;
			}

			std::optional failure = rec::FindPipelineFailure(pipeline);
			if (failure.has_value())
			{
				LOG_ERROR("Refused a pipeline [REASON: {}]", failure.value());
				return;
			}

			BindPipeline(std::move(pipeline));
		} break;
		case rec::RecordRoutine::StopRecording:
		{
			StopRecording();
		} break;
		case rec::RecordRoutine::StartRecording:
		{
			StartRecording();
		} break;
		case rec::RecordRoutine::ConnectNotifier:
		{
			uint32_t channel = 0;
			if (!reader.TryRead(channel))
			{
				LOG_ERROR("Failed to read the notifier's channel, the packet has {} bytes", packet.size());
				return;
			}

			ConnectNotifier(channel);
		} break;
		default:
		{
			LOG_ERROR("Received an unknown routine [ID: {:X}]", static_cast<uint64_t>(routine));
		} break;
		}
	}

	void RecordInterface::ConnectNotifier(uint32_t channel)
	{
		m_Notifier = std::make_unique<RecordNotifier>(m_Pipe, channel);
	}

	void RecordInterface::SaveClip()
	{
		if (m_ReplayBuffer == nullptr ||
			!m_ReplayBuffer->IsActive())
		{
			return;
		}

		m_ReplayBuffer->Save();
	}

	void RecordInterface::StopRecording()
	{
		m_WantsRecording = false;
		StopReplayBuffer();
	}

	void RecordInterface::StartRecording()
	{
		if (m_ReplayBuffer == nullptr)
		{
			return;
		}

		m_WantsRecording = true;
		if (IsReplayBufferBusy())
		{
			return;
		}

		StartReplayBuffer();
	}

	void RecordInterface::BindPipeline(rec::Pipeline&& config)
	{
		OGG_ASSERT(!rec::FindPipelineFailure(config).has_value()); // checked by the caller

		if (IsReplayBufferBusy())
		{
			m_PendingPipeline = std::move(config);
			StopReplayBuffer();
			return;
		}

		ApplyPipeline(std::move(config));
	}

	bool RecordInterface::IsReplayBufferBusy() const
	{
		if (m_IsStopping)
		{
			return true;
		}

		if (m_ReplayBuffer == nullptr)
		{
			return false;
		}

		return m_ReplayBuffer->IsActive();
	}

	void RecordInterface::StartReplayBuffer()
	{
		if (m_ReplayBuffer == nullptr)
		{
			m_WantsRecording = false;
			return;
		}

		if (!m_ReplayBuffer->Start())
		{
			LOG_ERROR("Failed to start the replay buffer");

			m_WantsRecording = false;
		}
	}

	void RecordInterface::StopReplayBuffer()
	{
		if (m_IsStopping)
		{
			return;
		}

		if (m_ReplayBuffer == nullptr ||
			!m_ReplayBuffer->IsActive())
		{
			return;
		}

		m_IsStopping = true;
		m_ReplayBuffer->Stop();
	}

	void RecordInterface::OnReplayBufferStopped()
	{
		// Not stopped by us: OBS gave up on its own (encoder or disk failure), so don't restart into the same failure.
		if (!m_IsStopping)
		{
			LOG_WARN("Replay buffer stopped on its own, not restarting");

			m_WantsRecording = false;
		}

		m_IsStopping = false;

		std::optional size = std::exchange(m_PendingSize, std::nullopt);
		if (size.has_value())
		{
			m_SourceSize = size.value();
			ResetVideoConfig();
		}

		std::optional pipeline = std::exchange(m_PendingPipeline, std::nullopt);
		if (pipeline.has_value())
		{
			ApplyPipeline(std::move(pipeline.value()));
		}

		if (!m_WantsRecording)
		{
			return;
		}

		StartReplayBuffer();
	}

	void RecordInterface::OnSourceSizeChanged(const SizeU& size)
	{
		if (m_PendingSize.value_or(m_SourceSize) == size)
		{
			return;
		}

		// The canvas can't be resized while the replay buffer encodes from it.
		if (IsReplayBufferBusy())
		{
			m_PendingSize = size;
			StopReplayBuffer();
			return;
		}

		m_SourceSize = size;
		ResetVideoConfig();
	}

	void RecordInterface::ApplyPipeline(rec::Pipeline&& config)
	{
		m_VideoConfig = std::move(config.m_VideoConfig);
		m_AudioConfig = std::move(config.m_AudioConfig);

		if (!ResetAudioConfig())
		{
			return;
		}

		if (!ResetVideoConfig())
		{
			return;
		}

		auto& videoSource = config.m_VideoMix.m_Source;
		if (!std::holds_alternative<rec::GameVideo>(videoSource))
		{
			LOG_ERROR("Failed to bind pipeline: unsupported video source");
			return;
		}

		SetOBSOutputSource(0, m_GameCapture->Value());

		m_GameCapture->SetAudioMixMask(0);

		for (rec::AudioMixed& audio : config.m_AudioMixes)
		{
			if (std::holds_alternative<rec::GameAudio>(audio.m_Source))
			{
				m_GameCapture->SetAudioMixMask(audio.m_MixMask);
			}
		}

		auto& output = config.m_Output;
		if (std::holds_alternative<rec::ReplayBuffer>(output))
		{
			m_ReplayBuffer = ReplayBuffer::Create(std::get<rec::ReplayBuffer>(output), SelectContainer(config.m_AudioEncoders), ReplayBufferNotifier::Create(m_Reference.LockWeak(), m_Queue));
			if (m_ReplayBuffer == nullptr)
			{
				LOG_ERROR("Failed to bind pipeline: couldn't create the replay buffer");
				return;
			}
		}
		else
		{
			LOG_ERROR("Failed to bind pipeline: unsupported output");
			return;
		}

		Scoped videoEncoder = CreateVideoEncoder(config.m_VideoEncoder);
		if (videoEncoder.IsInvalid())
		{
			LOG_ERROR("Failed to bind pipeline: couldn't create the video encoder");
			return;
		}

		videoEncoder->SetVideo(GetOBSVideo());

		m_ReplayBuffer->SetVideoEncoder(videoEncoder.Value());

		for (size_t i = 0; i < config.m_AudioEncoders.size(); ++i)
		{
			Scoped audioEncoder = CreateAudioEncoder(config.m_AudioEncoders[i], i);
			if (audioEncoder.IsInvalid())
			{
				LOG_ERROR("Failed to bind pipeline: couldn't create the audio encoder for track {}", i);
				return;
			}

			audioEncoder->SetAudio(GetOBSAudio());

			m_ReplayBuffer->SetAudioEncoder(audioEncoder.Value(), i);
		}
	}

	bool RecordInterface::ResetAudioConfig()
	{
		obs::AudioInfo settings = obs::AudioInfo
		{
			.m_SamplesPerSecond = m_AudioConfig.m_SamplesPerSecond,
			.m_Layout = static_cast<obs::SpeakerLayout>(m_AudioConfig.m_Layout)
		};

		// A reset interrupts audio, and libobs rebuilds a source's resampler only when its input format changes, so
		// existing sources keep converting to the old format (a wrong rate, or a crash on more channels).
		// Unchanged settings are left alone; changing them is still broken.
		std::optional current = GetOBSAudioSettings();
		if (current == settings)
		{
			return true;
		}

		if (!SetOBSAudioSettings(settings))
		{
			return false;
		}

		if (m_ReplayBuffer == nullptr)
		{
			return true;
		}

		obs::Audio audio = GetOBSAudio();

		for (size_t i = 0; i < MAX_OUTPUT_AUDIO_ENCODERS; ++i)
		{
			obs::EncoderAudio encoder = m_ReplayBuffer->GetAudioEncoder(i);
			if (encoder.IsInvalid())
			{
				continue;
			}

			encoder.SetAudio(audio);
		}

		return true;
	}

	bool RecordInterface::ResetVideoConfig()
	{
		obs::VideoInfo settings = obs::VideoInfo
		{
			.m_BaseSize = m_SourceSize,
			.m_OutputSize = m_VideoConfig.m_Resolution.value_or(m_SourceSize),

			.m_Adapter = 0,
			.m_GpuConversion = true,

			.m_FpsNumerator = m_VideoConfig.m_Framerate,
			.m_FpsDenominator = 1,

			.m_Format = obs::VideoFormat::Format_NV12, // NVENC encodes straight from the canvas texture only in NV12

			.m_ScaleType = static_cast<obs::ScaleType>(m_VideoConfig.m_ScaleType),

			.m_RangeType = obs::VideoRangeType::Partial, // Rec. 709 limited range, what players assume
			.m_ColorSpace = obs::VideoColorSpace::Space_709
		};

		if (!SetOBSVideoSettings(settings))
		{
			return false;
		}

		if (m_ReplayBuffer == nullptr)
		{
			return true;
		}

		obs::Video video = GetOBSVideo();

		obs::EncoderVideo encoder = m_ReplayBuffer->GetVideoEncoder();
		if (encoder.IsInvalid())
		{
			return true;
		}

		encoder.SetVideo(video);
		return true;
	}
}
