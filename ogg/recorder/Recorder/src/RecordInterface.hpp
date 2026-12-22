#pragma once

#include "RecordNotifier.hpp"

#include "Objects/Outputs/ReplayBuffer.hpp"
#include "Objects/Sources/GameCapture.hpp"

#include <IPC/ChannelPipe.hpp>
#include <Queues/ThreadQueue.hpp>
#include <Pipelines/Pipeline.hpp>

#include <optional>
#include <span>
#include <stdint.h>

namespace ogg
{
	// Records one process. Used only on its queue.
	class RecordInterface final : public PacketReceiver
	{
	private:
		// Both notifiers post to the interface's queue: they may be called from OBS's threads, and what an event triggers
		// may replace the object that sent it.
		class GameCaptureNotifier final : public GameCapture::Notifier
		{
		public:
			GameCaptureNotifier(WeakRef<RecordInterface>&& reference, std::shared_ptr<ThreadQueue>&& queue);

		public:
			GameCaptureNotifier(GameCaptureNotifier&& rhs) = delete;
			GameCaptureNotifier(const GameCaptureNotifier& rhs) = delete;

		public:
			~GameCaptureNotifier() final = default;

		public:
			GameCaptureNotifier& operator=(GameCaptureNotifier&& rhs) = delete;
			GameCaptureNotifier& operator=(const GameCaptureNotifier& rhs) = delete;

		public:
			static std::unique_ptr<GameCaptureNotifier> Create(WeakRef<RecordInterface> reference, std::shared_ptr<ThreadQueue> queue);

		public:
			void OnSizeChanged(const SizeU& size) final;

		private:
			WeakRef<RecordInterface> m_Interface;
			std::shared_ptr<ThreadQueue> m_Queue;
		};

		class ReplayBufferNotifier final : public ReplayBuffer::Notifier
		{
		public:
			ReplayBufferNotifier(WeakRef<RecordInterface>&& reference, std::shared_ptr<ThreadQueue>&& queue);

		public:
			ReplayBufferNotifier(ReplayBufferNotifier&& rhs) = delete;
			ReplayBufferNotifier(const ReplayBufferNotifier& rhs) = delete;

		public:
			~ReplayBufferNotifier() final = default;

		public:
			ReplayBufferNotifier& operator=(ReplayBufferNotifier&& rhs) = delete;
			ReplayBufferNotifier& operator=(const ReplayBufferNotifier& rhs) = delete;

		public:
			static std::unique_ptr<ReplayBufferNotifier> Create(WeakRef<RecordInterface> reference, std::shared_ptr<ThreadQueue> queue);

		public:
			void OnStopped() final;

		public:
			void OnSaved(std::string&& path) final;

		private:
			WeakRef<RecordInterface> m_Interface;
			std::shared_ptr<ThreadQueue> m_Queue;
		};

	public:
		RecordInterface(ChannelPipe* pipe, std::shared_ptr<ThreadQueue>&& queue);

	public:
		RecordInterface(RecordInterface&& rhs) = delete;
		RecordInterface(const RecordInterface& rhs) = delete;

	public:
		~RecordInterface() noexcept final;

	public:
		RecordInterface& operator=(RecordInterface&& rhs) = delete;
		RecordInterface& operator=(const RecordInterface& rhs) = delete;

	public:
		static std::unique_ptr<RecordInterface> Create(uint32_t target, ChannelPipe* pipe, std::shared_ptr<ThreadQueue> queue); // the pipe, where its notifier's channel is, outlives it

	public:
		void Execute(const std::span<const uint8_t>& packet) final; // runs the rec::RecordRoutine it names, a bad packet is logged and dropped

	public:
		void ConnectNotifier(uint32_t channel);

	public:
		void SaveClip();

	public:
		void StopRecording();
		void StartRecording();

	public:
		void BindPipeline(rec::Pipeline&& config); // must pass rec::FindPipelineFailure

	private:
		bool IsReplayBufferBusy() const; // running or stopping: changes wait until it stops

	private:
		void StartReplayBuffer();
		void StopReplayBuffer();

	private:
		void OnReplayBufferStopped();
		void OnSourceSizeChanged(const SizeU& size);

	private:
		void ApplyPipeline(rec::Pipeline&& config);

	private:
		bool ResetAudioConfig();
		bool ResetVideoConfig();

	private:
		bool m_WantsRecording = false; // what JS last asked for, restored after changes that need a stop
		bool m_IsStopping = false; // stopped by us, deactivation not handled yet

	private:
		rec::VideoConfig m_VideoConfig;
		rec::AudioConfig m_AudioConfig;

	private:
		SizeU m_SourceSize = SizeU(1920, 1080);

	private:
		std::optional<SizeU> m_PendingSize;
		std::optional<rec::Pipeline> m_PendingPipeline;

	private:
		std::unique_ptr<GameCapture> m_GameCapture;
		std::unique_ptr<ReplayBuffer> m_ReplayBuffer;

	private:
		std::shared_ptr<ThreadQueue> m_Queue;
		ChannelPipe* m_Pipe = nullptr;
		std::unique_ptr<RecordNotifier> m_Notifier; // null until one connects

	private:
		ReferenceFactory<RecordInterface> m_Reference = this;
	};
}
