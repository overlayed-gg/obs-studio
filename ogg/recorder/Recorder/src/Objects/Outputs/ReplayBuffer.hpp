#pragma once

#include <Containers/ReferenceFactory.hpp>

#include <OBS/Callbacks/SignalHandler.hpp>
#include <OBS/Callbacks/Calldata.hpp>
#include <OBS/Objects/Output.hpp>

#include <Outputs/ReplayBuffer.hpp>

namespace ogg
{
	class ReplayBuffer
	{
	public:
		enum class Container
		{
			MP4,
			MKV
		};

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
			virtual void OnStopped() = 0;

		public:
			virtual void OnSaved(std::string&& path) = 0;
		};

	public:
		ReplayBuffer() = default;

	public:
		ReplayBuffer(Scoped<obs::Output>&& output, Scoped<obs::Calldata>&& calldata, std::unique_ptr<Notifier>&& notifier);

	public:
		ReplayBuffer(ReplayBuffer&& rhs) = delete;
		ReplayBuffer(const ReplayBuffer& rhs) = delete;

	public:
		~ReplayBuffer() noexcept;

	public:
		ReplayBuffer& operator=(ReplayBuffer&& rhs) = delete;
		ReplayBuffer& operator=(const ReplayBuffer& rhs) = delete;

	public:
		static std::unique_ptr<ReplayBuffer> Create(const rec::ReplayBuffer& config, Container container, std::unique_ptr<Notifier> notifier); // notifier is called from OBS's output threads

	public:
		bool IsActive() const;

	public:
		obs::EncoderVideo GetVideoEncoder() const;
		obs::EncoderAudio GetAudioEncoder(size_t index) const;

	public:
		void SetVideoEncoder(const obs::EncoderVideo& encoder) const;
		void SetAudioEncoder(const obs::EncoderAudio& encoder, size_t index) const;

	public:
		bool Save() const;

	public:
		bool Start() const;
		void Stop() const;

	private:
		void NotifySaved() const;
		void NotifyStopped() const;

	private:
		Scoped<obs::Output> m_Output;
		Scoped<obs::Calldata> m_Calldata;

	private:
		obs::SignalConnection m_SavedSignal;
		obs::SignalConnection m_StoppedSignal;

		std::unique_ptr<Notifier> m_Notifier;

	private:
		ReferenceFactory<ReplayBuffer> m_Reference = this;
	};
}
