#pragma once

#include <IPC/ChannelPipe.hpp>

#include <string_view>

namespace ogg
{
	// Reports to the notifier at the other end of its channel, which it closes when destroyed.
	class RecordNotifier
	{
	public:
		RecordNotifier(ChannelPipe* pipe, uint32_t channel); // the pipe outlives it

	public:
		RecordNotifier(RecordNotifier&& rhs) = delete;
		RecordNotifier(const RecordNotifier& rhs) = delete;

	public:
		~RecordNotifier() noexcept;

	public:
		RecordNotifier& operator=(RecordNotifier&& rhs) = delete;
		RecordNotifier& operator=(const RecordNotifier& rhs) = delete;

	public:
		void OnSaved(const std::string_view& path) const;

	private:
		uint32_t m_Channel = 0;

	private:
		ChannelPipe* m_Pipe = nullptr;
	};
}
