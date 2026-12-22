#pragma once

#include <assert.h>

#include <source_location>
#include <string>
#include <string_view>

// debug only: under NDEBUG the condition isn't evaluated
#ifdef NDEBUG
#define OGG_ASSERT(...) ((void)0)
#else
#define OGG_ASSERT(...) ogg::Assert(static_cast<bool>(__VA_ARGS__), L"" #__VA_ARGS__)

namespace ogg
{
	inline void Assert(bool condition, const wchar_t* expression, const std::source_location& location = std::source_location::current())
	{
		if (!condition)
		{
			std::string_view file = location.file_name();
			_wassert(expression, std::wstring(file.begin(), file.end()).c_str(), location.line());
		}
	}
}
#endif
