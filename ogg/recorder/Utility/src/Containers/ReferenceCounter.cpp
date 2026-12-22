#include "Containers/ReferenceCounter.hpp"

namespace ogg
{
	ReferenceCounter* ReferenceCounter::Create()
	{
		return new ReferenceCounter();
	}

	bool ReferenceCounter::LockStrong()
	{
		size_t expected = m_Strong.load();
		while (true)
		{
			if (expected == 0)
			{
				return false;
			}

			if (m_Strong.compare_exchange_strong(expected, expected + 1))
			{
				break;
			}
		}

		++m_Weak;
		return true;
	}

	size_t ReferenceCounter::ReferenceWeak()
	{
		return ++m_Weak;
	}

	size_t ReferenceCounter::UnreferenceWeak()
	{
		size_t count = --m_Weak;
		if (count == 0)
		{
			delete this;
			return 0;
		}

		return count;
	}

	size_t ReferenceCounter::UnreferenceStrong()
	{
		size_t count = --m_Strong;
		if (count <= 1)
		{
			m_Strong.notify_all();
		}

		UnreferenceWeak();
		return count;
	}

	void ReferenceCounter::UnreferenceLastStrong()
	{
		while (true)
		{
			size_t count = 1;
			if (m_Strong.compare_exchange_strong(count, 0))
			{
				break;
			}

			m_Strong.wait(count);
		}

		UnreferenceWeak();
	}
}
