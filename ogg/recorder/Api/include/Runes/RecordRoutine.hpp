#pragma once

#include <stdint.h>

namespace ogg::rec
{
	// What a packet to the recorder starts with, its arguments follow.
	enum class RecordRoutine : uint64_t
	{
		SaveClip = 0xc50cc4c0995c3599,
		BindPipeline = 0xd5ce769d858f9bc7, // takes a Pipeline
		StopRecording = 0xe2403db8704e8bb3,
		StartRecording = 0xc82a19ea3f6727c5,
		ConnectNotifier = 0x8f73380896a7c0d6 // takes its uint32 channel
	};

	// The same for a packet to the notifier.
	enum class NotifierRoutine : uint64_t
	{
		Saved = 0xd996514834bd8f62 // takes the clip's path
	};
}
