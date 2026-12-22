#pragma once

#include <atomic>

namespace ogg
{
	class ReferenceCounter
	{
	private:
		ReferenceCounter() = default;

	public:
		ReferenceCounter(ReferenceCounter&& rhs) = delete;
		ReferenceCounter(const ReferenceCounter& rhs) = delete;

	public:
		~ReferenceCounter() = default;

	public:
		ReferenceCounter& operator=(ReferenceCounter&& rhs) = delete;
		ReferenceCounter& operator=(const ReferenceCounter& rhs) = delete;

	public:
		static ReferenceCounter* Create();

	public:
		bool LockStrong();

	public:
		size_t ReferenceWeak();
		size_t UnreferenceWeak();

	public:
		size_t UnreferenceStrong();

	public:
		void UnreferenceLastStrong();

	private:
		std::atomic<size_t> m_Weak = 1;
		std::atomic<size_t> m_Strong = 1;
	};
}
