#pragma once

#include <functional>
#include <memory>

namespace ogg
{
	// Runs tasks, in order, on the thread that created it.
	class ThreadQueue
	{
	public:
		ThreadQueue(void*&& thread);

	public:
		ThreadQueue(ThreadQueue&& rhs) = delete;
		ThreadQueue(const ThreadQueue& rhs) = delete;

	public:
		~ThreadQueue() noexcept;

	public:
		ThreadQueue& operator=(ThreadQueue&& rhs) = delete;
		ThreadQueue& operator=(const ThreadQueue& rhs) = delete;

	public:
		static std::shared_ptr<ThreadQueue> Create();
		static void Run(const std::weak_ptr<ThreadQueue>& queue); // on the queue's thread, returns once nothing holds the queue

	public:
		void DispatchTask(std::function<void()> task);

	private:
		void* m_Thread = nullptr; // owned handle
	};
}
