#pragma once

#include "ReferenceCounter.hpp"

namespace ogg
{
	template<typename ObjectT>
	class StrongRef
	{
	public:
		StrongRef() = default;

	public:
		inline StrongRef(ObjectT* object, ReferenceCounter* counter) :
			m_Counter(counter),
			m_Object(object)
		{
		}

	public:
		inline StrongRef(StrongRef&& rhs) = delete;
		inline StrongRef(const StrongRef& rhs) = delete;

	public:
		inline ~StrongRef()
		{
			Reset();
		}

	public:
		inline StrongRef& operator=(StrongRef&& rhs) = delete;
		inline StrongRef& operator=(const StrongRef& rhs) = delete;

	public:
		inline ObjectT* operator->() const
		{
			return m_Object;
		}

	public:
		inline bool IsValid() const
		{
			return m_Counter != nullptr;
		}

		inline bool IsInvalid() const
		{
			return !IsValid();
		}

	public:
		inline bool Reset()
		{
			if (m_Counter == nullptr)
			{
				return true;
			}

			m_Counter->UnreferenceStrong();

			m_Counter = nullptr;
			m_Object = nullptr;
			return true;
		}

	private:
		ObjectT* m_Object = nullptr;
		ReferenceCounter* m_Counter = nullptr;
	};

	template<typename ObjectT>
	class WeakRef
	{
	public:
		WeakRef() = default;

	public:
		inline WeakRef(ObjectT* object, ReferenceCounter* counter) :
			m_Counter(counter),
			m_Object(object)
		{
		}

	public:
		inline WeakRef(WeakRef&& rhs) noexcept :
			m_Object(rhs.m_Object),
			m_Counter(rhs.m_Counter)
		{
			rhs.m_Object = nullptr;
			rhs.m_Counter = nullptr;
		}

		inline WeakRef(const WeakRef& rhs) noexcept :
			m_Object(rhs.m_Object),
			m_Counter(rhs.m_Counter)
		{
			if (m_Counter != nullptr)
			{
				m_Counter->ReferenceWeak();
			}
		}

	public:
		inline ~WeakRef()
		{
			Reset();
		}

	public:
		inline WeakRef& operator=(WeakRef&& rhs) = delete;
		inline WeakRef& operator=(const WeakRef& rhs) = delete;

	public:
		inline bool Reset()
		{
			if (m_Counter == nullptr)
			{
				return true;
			}

			m_Counter->UnreferenceWeak();

			m_Counter = nullptr;
			m_Object = nullptr;
			return true;
		}

	public:
		inline StrongRef<ObjectT> Lock() const
		{
			if (m_Counter == nullptr || !m_Counter->LockStrong())
			{
				return StrongRef<ObjectT>();
			}

			return StrongRef<ObjectT>(m_Object, m_Counter);
		}

	private:
		ObjectT* m_Object = nullptr;
		ReferenceCounter* m_Counter = nullptr;
	};

	template<typename ObjectT>
	class ReferenceFactory
	{
	public:
		inline ReferenceFactory(ObjectT* object) :
			m_Counter(ReferenceCounter::Create()),
			m_Object(object)
		{
		}

	public:
		ReferenceFactory(ReferenceFactory&& rhs) = delete;
		ReferenceFactory(const ReferenceFactory& rhs) = delete;

	public:
		inline ~ReferenceFactory()
		{
			Reset();
		}

	public:
		ReferenceFactory& operator=(ReferenceFactory&& rhs) = delete;
		ReferenceFactory& operator=(const ReferenceFactory& rhs) = delete;

	public:
		inline bool Reset()
		{
			if (m_Counter == nullptr)
			{
				return true;
			}

			m_Counter->UnreferenceLastStrong();
			m_Counter = nullptr;
			return true;
		}

	public:
		inline WeakRef<ObjectT> LockWeak() const
		{
			m_Counter->ReferenceWeak();

			return WeakRef(m_Object, m_Counter);
		}

	private:
		ObjectT* m_Object = nullptr;
		ReferenceCounter* m_Counter = nullptr;
	};
}
