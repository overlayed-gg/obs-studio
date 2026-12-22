#pragma once

#include "OBSData.hpp"
#include "OBSVideoIo.hpp"
#include "OBSAudioIo.hpp"
#include "OBSCallbacks.hpp"

#include <Geometry/Size.hpp>
#include <obs.h>

#include <optional>

#define NULL_OBS_SOURCE static_cast<ogg::obs::core::Source>(nullptr)
#define NULL_OBS_OUTPUT static_cast<ogg::obs::core::Output>(nullptr)
#define NULL_OBS_ENCODER static_cast<ogg::obs::core::Encoder>(nullptr)

namespace ogg::obs::core
{
	using Source = ::obs_source_t*;
	using Output = ::obs_output_t*;
	using Encoder = ::obs_encoder_t*;

	enum class ScaleType
	{
		Disabled = ::OBS_SCALE_DISABLE,
		Point = ::OBS_SCALE_POINT,
		Bicubic = ::OBS_SCALE_BICUBIC,
		Bilinear = ::OBS_SCALE_BILINEAR,
		Lanczos = ::OBS_SCALE_LANCZOS,
		Area = ::OBS_SCALE_AREA
	};

	struct VideoInfo
	{
		SizeU m_BaseSize;
		SizeU m_OutputSize;

		uint32_t m_Adapter = 0;

		bool m_GpuConversion = false;

		uint32_t m_FpsNumerator = 60;
		uint32_t m_FpsDenominator = 1;

		VideoFormat m_Format = VideoFormat::None;
		ScaleType m_ScaleType = ScaleType::Disabled;
		VideoRangeType m_RangeType = VideoRangeType::Default;
		VideoColorSpace m_ColorSpace = VideoColorSpace::Default;
	};

	struct AudioInfo
	{
		uint32_t m_SamplesPerSecond = 44100;
		SpeakerLayout m_Layout = SpeakerLayout::Stereo;

		bool operator==(const AudioInfo& rhs) const = default;
		bool operator!=(const AudioInfo& rhs) const = default;
	};

	bool IsInitialized();

	bool Startup(const std::string_view& locale);
	void Shutdown();

	std::optional<AudioInfo> GetAudioInfo();
	bool SetAudioInfo(const AudioInfo& info);
	int32_t SetVideoInfo(const VideoInfo& info, const std::string_view& backendPath = std::string_view()); // OBS_VIDEO_*, the backend is only read on the first call

	int32_t LoadPlugin(const std::string_view& libPath, const std::string_view& dataPath); // MODULE_*
	void FinishPluginLoading();

	// libobs's own copy of the id, empty when nothing registered it
	std::string_view FindSourceType(const std::string_view& id);
	std::string_view FindOutputType(const std::string_view& id);
	std::string_view FindEncoderType(const std::string_view& id);

	void SetEncoderVideo(Encoder encoder, Video video);
	void SetEncoderAudio(Encoder encoder, Audio audio);

	void SetSourceAudioMixers(Source source, uint32_t mask);

	void SetOutputVideoEncoder(Output output, size_t index, Encoder encoder);
	void SetOutputAudioEncoder(Output output, size_t index, Encoder encoder);

	bool StartOutput(Output output);
	void StopOutput(Output output);

	bool IsOutputActive(Output output);

	Video GetMainVideo();
	Audio GetMainAudio();

	SizeU GetSourceSize(Source source);

	ProcHandler GetOutputProcHandler(Output output);

	SignalHandler GetSourceSignalHandler(Source source);
	SignalHandler GetOutputSignalHandler(Output output);

	Encoder GetOutputVideoEncoder(Output output, size_t index);
	Encoder GetOutputAudioEncoder(Output output, size_t index);

	Source CreateSource(const std::string_view& id, const std::string_view& name, Data settings);
	Output CreateOutput(const std::string_view& id, const std::string_view& name, Data settings);

	Encoder CreateVideoEncoder(const std::string_view& id, const std::string_view& name, Data settings);
	Encoder CreateAudioEncoder(const std::string_view& id, const std::string_view& name, Data settings, size_t mixerIndex);

	void ClearOutputSource(uint32_t channel);
	void SetOutputSource(uint32_t channel, Source source);

	void UnreferenceSource(Source source);
	void UnreferenceOutput(Output output);
	void UnreferenceEncoder(Encoder encoder);
}
