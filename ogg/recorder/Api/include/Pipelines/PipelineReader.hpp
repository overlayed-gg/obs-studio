#pragma once

#include "Pipeline.hpp"

#include <Serialization/ByteReader.hpp>

#include <variant>

// Reads what rune::RecordInterface's remotes write: a struct's fields in order; optionals as a bool, then the value;
// vectors as a uint32 count, then the elements; variants as a bool (false for std::monostate), then a uint32 index into
// the types after it and the value.
namespace ogg::rec
{
	inline bool TryRead(ByteReader& reader, VideoConfig& value)
	{
		bool hasResolution = false;
		if (!reader.TryRead(value.m_Framerate) ||
			!reader.TryRead(value.m_ScaleType) ||
			!reader.TryRead(hasResolution))
		{
			return false;
		}

		if (!hasResolution)
		{
			value.m_Resolution = std::nullopt;
			return true;
		}

		SizeU& resolution = value.m_Resolution.emplace();
		return reader.TryRead(resolution.width) &&
			   reader.TryRead(resolution.height);
	}

	inline bool TryRead(ByteReader& reader, AudioConfig& value)
	{
		return reader.TryRead(value.m_SamplesPerSecond) &&
			   reader.TryRead(value.m_Layout);
	}

	inline bool TryRead(ByteReader& reader, GameVideo& value)
	{
		return true;
	}

	inline bool TryRead(ByteReader& reader, GameAudio& value)
	{
		return true;
	}

	inline bool TryRead(ByteReader& reader, VideoEncoderSettings& value) // AV1Encoder and HEVCEncoder too
	{
		return reader.TryRead(value.m_Lookahead) &&
			   reader.TryRead(value.m_PsychoVisualTuning) &&
			   reader.TryRead(value.m_BFrames) &&
			   reader.TryRead(value.m_CQLevel) &&
			   reader.TryRead(value.m_Bitrate) &&
			   reader.TryRead(value.m_MaxBitrate) &&
			   reader.TryRead(value.m_KeyFrameIntervalSec) &&
			   reader.TryRead(value.m_Preset) &&
			   reader.TryRead(value.m_Tuning) &&
			   reader.TryRead(value.m_Multipass) &&
			   reader.TryRead(value.m_RateControl);
	}

	inline bool TryRead(ByteReader& reader, H264Encoder& value)
	{
		return TryRead(reader, static_cast<VideoEncoderSettings&>(value)) &&
			   reader.TryRead(value.m_Profile);
	}

	inline bool TryRead(ByteReader& reader, AACEncoder& value)
	{
		return reader.TryRead(value.m_Bitrate);
	}

	inline bool TryRead(ByteReader& reader, OpusEncoder& value)
	{
		return reader.TryRead(value.m_Bitrate);
	}

	inline bool TryRead(ByteReader& reader, FLACEncoder& value)
	{
		return true;
	}

	inline bool TryRead(ByteReader& reader, ALACEncoder& value)
	{
		return true;
	}

	inline bool TryRead(ByteReader& reader, PCMEncoder& value)
	{
		return reader.TryRead(value.m_Format);
	}

	inline bool TryRead(ByteReader& reader, ReplayBuffer& value)
	{
		return reader.TryRead(value.m_MaxTime) &&
			   reader.TryRead(value.m_MaxSize) &&
			   reader.TryRead(value.m_Directory) &&
			   reader.TryRead(value.m_Format);
	}

	template<typename AlternativeT, typename VariantT>
	inline bool TryReadAlternative(ByteReader& reader, VariantT& value)
	{
		AlternativeT alternative;
		if (!TryRead(reader, alternative))
		{
			return false;
		}

		value = std::move(alternative);
		return true;
	}

	template<typename... ValueTs>
	inline bool TryRead(ByteReader& reader, std::variant<std::monostate, ValueTs...>& value)
	{
		bool hasValue = false;
		if (!reader.TryRead(hasValue))
		{
			return false;
		}

		if (!hasValue)
		{
			value = std::monostate();
			return true;
		}

		uint32_t index = 0;
		if (!reader.TryRead(index))
		{
			return false;
		}

		uint32_t current = 0;
		return ((index == current++ && TryReadAlternative<ValueTs>(reader, value)) || ...); // false for an unknown index
	}

	inline bool TryRead(ByteReader& reader, VideoMixed& value)
	{
		return TryRead(reader, value.m_Source);
	}

	inline bool TryRead(ByteReader& reader, AudioMixed& value)
	{
		return reader.TryRead(value.m_MixMask) &&
			   TryRead(reader, value.m_Source);
	}

	template<typename ValueT>
	inline bool TryRead(ByteReader& reader, std::vector<ValueT>& values)
	{
		uint32_t count = 0;
		if (!reader.TryRead(count))
		{
			return false;
		}

		values.clear(); // nothing is reserved: the count isn't checked against the data
		for (uint32_t i = 0; i < count; ++i)
		{
			if (!TryRead(reader, values.emplace_back()))
			{
				return false;
			}
		}

		return true;
	}

	inline bool TryRead(ByteReader& reader, Pipeline& value)
	{
		return TryRead(reader, value.m_VideoConfig) &&
			   TryRead(reader, value.m_AudioConfig) &&
			   TryRead(reader, value.m_VideoMix) &&
			   TryRead(reader, value.m_VideoEncoder) &&
			   TryRead(reader, value.m_AudioMixes) &&
			   TryRead(reader, value.m_AudioEncoders) &&
			   TryRead(reader, value.m_Output);
	}
}
