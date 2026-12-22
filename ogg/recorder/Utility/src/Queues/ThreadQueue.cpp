#include "Queues/ThreadQueue.hpp"
#include "Helpers/Utility.hpp"
#include "Logging/Logger.hpp"

#include <Windows.h>
#include <utility>

namespace ogg
{
	static void __stdcall RunTask(ULONG_PTR param)
	{
		std::unique_ptr task = std::unique_ptr<std::function<void()>>(reinterpret_cast<std::function<void()>*>(param));
		(*task)();
	}

	ThreadQueue::ThreadQueue(void*&& thread) :
		m_Thread(std::exchange(thread, nullptr))
	{
		OGG_ASSERT(m_Thread != nullptr);
	}

	ThreadQueue::~ThreadQueue() noexcept
	{
		DispatchTask([]() {}); // wakes Run
		::CloseHandle(m_Thread);
	}

	std::shared_ptr<ThreadQueue> ThreadQueue::Create()
	{
		HANDLE thread = ::OpenThread(THREAD_SET_CONTEXT, false, ::GetCurrentThreadId());
		if (thread == nullptr)
		{
			DWORD error = ::GetLastError(); // the first log replaces it
			LOG_ERROR("Failed to open the queue's thread [WIN32: {}]", error);
			return nullptr;
		}

		return std::make_shared<ThreadQueue>(std::move(thread));
	}

	void ThreadQueue::Run(const std::weak_ptr<ThreadQueue>& queue)
	{
		while (!queue.expired())
		{
			::SleepEx(INFINITE, true);
		}

		::SleepEx(0, true); // what was dispatched before it went
	}

	void ThreadQueue::DispatchTask(std::function<void()> task)
	{
		std::unique_ptr param = std::make_unique<std::function<void()>>(std::move(task));
		if (!::QueueUserAPC(&RunTask, m_Thread, reinterpret_cast<ULONG_PTR>(param.get())))
		{
			DWORD error = ::GetLastError(); // the first log replaces it
			LOG_ERROR("Failed to dispatch a task [WIN32: {}]", error);
			return;
		}

		param.release(); // RunTask frees it
	}
}
