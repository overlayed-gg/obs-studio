#include "OBS/Core/OBS.hpp"

#include <Helpers/Utility.hpp>

namespace ogg::obs::core
{
	bool IsInitialized()
	{
		return ::obs_initialized();
	}

	bool Startup(const std::string_view& locale)
	{
		OGG_ASSERT(locale.data()[locale.size()] == '\0');

		return ::obs_startup(locale.data(), nullptr, nullptr);
	}

	void Shutdown()
	{
		::obs_shutdown();
	}

	std::optional<AudioInfo> GetAudioInfo()
	{
		::obs_audio_info audio = {};
		if (!::obs_get_audio_info(&audio))
		{
			return std::nullopt;
		}

		return AudioInfo
		{
			.m_SamplesPerSecond = audio.samples_per_sec,
			.m_Layout = static_cast<SpeakerLayout>(audio.speakers)
		};
	}

	bool SetAudioInfo(const AudioInfo& info)
	{
		::obs_audio_info audio = ::obs_audio_info
		{
			.samples_per_sec = info.m_SamplesPerSecond,
			.speakers = static_cast<::speaker_layout>(info.m_Layout),
		};

		return ::obs_reset_audio(&audio);
	}

	int32_t SetVideoInfo(const VideoInfo& info, const std::string_view& backendPath)
	{
		OGG_ASSERT(backendPath.empty() || backendPath.data()[backendPath.size()] == '\0');

		::obs_video_info video = ::obs_video_info
		{
			.graphics_module = backendPath.empty() ? nullptr : backendPath.data(),

			.fps_num = info.m_FpsNumerator,
			.fps_den = info.m_FpsDenominator,

			.base_width = info.m_BaseSize.width,
			.base_height = info.m_BaseSize.height,

			.output_width = info.m_OutputSize.width,
			.output_height = info.m_OutputSize.height,

			.output_format = static_cast<::video_format>(info.m_Format),

			.adapter = info.m_Adapter,
			.gpu_conversion = info.m_GpuConversion,

			.colorspace = static_cast<::video_colorspace>(info.m_ColorSpace),

			.range = static_cast<::video_range_type>(info.m_RangeType),
			.scale_type = static_cast<::obs_scale_type>(info.m_ScaleType)
		};

		return ::obs_reset_video(&video);
	}

	int32_t LoadPlugin(const std::string_view& libPath, const std::string_view& dataPath)
	{
		OGG_ASSERT(libPath.data()[libPath.size()] == '\0');
		OGG_ASSERT(dataPath.data()[dataPath.size()] == '\0');

		::obs_module_t* module = nullptr;
		int32_t result = ::obs_open_module(&module, libPath.data(), dataPath.data());
		if (result != MODULE_SUCCESS)
		{
			return result;
		}

		if (!::obs_init_module(module))
		{
			return MODULE_ERROR;
		}

		return MODULE_SUCCESS;
	}

	void FinishPluginLoading()
	{
		::obs_post_load_modules();
	}

	static std::string_view FindType(const std::string_view& id, bool (*enumTypes)(size_t index, const char** id))
	{
		const char* current = nullptr;
		for (size_t i = 0; enumTypes(i, &current); ++i)
		{
			if (id == current)
			{
				return current;
			}
		}

		return std::string_view();
	}

	std::string_view FindSourceType(const std::string_view& id)
	{
		return FindType(id, &::obs_enum_source_types);
	}

	std::string_view FindOutputType(const std::string_view& id)
	{
		return FindType(id, &::obs_enum_output_types);
	}

	std::string_view FindEncoderType(const std::string_view& id)
	{
		return FindType(id, &::obs_enum_encoder_types);
	}

	void SetEncoderVideo(Encoder encoder, Video video)
	{
		::obs_encoder_set_video(encoder, video);
	}

	void SetEncoderAudio(Encoder encoder, Audio audio)
	{
		::obs_encoder_set_audio(encoder, audio);
	}

	void SetSourceAudioMixers(Source source, uint32_t mask)
	{
		::obs_source_set_audio_mixers(source, mask);
	}

	void SetOutputVideoEncoder(Output output, size_t index, Encoder encoder)
	{
		::obs_output_set_video_encoder2(output, encoder, index);
	}

	void SetOutputAudioEncoder(Output output, size_t index, Encoder encoder)
	{
		::obs_output_set_audio_encoder(output, encoder, index);
	}

	bool StartOutput(Output output)
	{
		return ::obs_output_start(output);
	}

	void StopOutput(Output output)
	{
		::obs_output_stop(output);
	}

	bool IsOutputActive(Output output)
	{
		return ::obs_output_active(output);
	}

	Video GetMainVideo()
	{
		return ::obs_get_video();
	}

	Audio GetMainAudio()
	{
		return ::obs_get_audio();
	}

	SizeU GetSourceSize(Source source)
	{
		uint32_t width = ::obs_source_get_width(source);
		uint32_t height = ::obs_source_get_height(source);

		return SizeU(width, height);
	}

	ProcHandler GetOutputProcHandler(Output output)
	{
		return ::obs_output_get_proc_handler(output);
	}

	SignalHandler GetSourceSignalHandler(Source source)
	{
		return ::obs_source_get_signal_handler(source);
	}

	SignalHandler GetOutputSignalHandler(Output output)
	{
		return ::obs_output_get_signal_handler(output);
	}

	Encoder GetOutputVideoEncoder(Output output, size_t index)
	{
		return ::obs_output_get_video_encoder2(output, index);
	}

	Encoder GetOutputAudioEncoder(Output output, size_t index)
	{
		return ::obs_output_get_audio_encoder(output, index);
	}

	Source CreateSource(const std::string_view& id, const std::string_view& name, Data settings)
	{
		OGG_ASSERT(id.data()[id.size()] == '\0');
		OGG_ASSERT(name.data()[name.size()] == '\0');

		return ::obs_source_create(id.data(), name.data(), settings, nullptr);
	}

	Output CreateOutput(const std::string_view& id, const std::string_view& name, Data settings)
	{
		OGG_ASSERT(id.data()[id.size()] == '\0');
		OGG_ASSERT(name.data()[name.size()] == '\0');

		return ::obs_output_create(id.data(), name.data(), settings, nullptr);
	}

	Encoder CreateVideoEncoder(const std::string_view& id, const std::string_view& name, Data settings)
	{
		OGG_ASSERT(id.data()[id.size()] == '\0');
		OGG_ASSERT(name.data()[name.size()] == '\0');

		return ::obs_video_encoder_create(id.data(), name.data(), settings, nullptr);
	}

	Encoder CreateAudioEncoder(const std::string_view& id, const std::string_view& name, Data settings, size_t mixerIndex)
	{
		OGG_ASSERT(id.data()[id.size()] == '\0');
		OGG_ASSERT(name.data()[name.size()] == '\0');

		return ::obs_audio_encoder_create(id.data(), name.data(), settings, mixerIndex, nullptr);
	}

	void ClearOutputSource(uint32_t channel)
	{
		::obs_set_output_source(channel, nullptr);
	}

	void SetOutputSource(uint32_t channel, Source source)
	{
		::obs_set_output_source(channel, source);
	}

	void UnreferenceSource(Source source)
	{
		::obs_source_release(source);
	}

	void UnreferenceOutput(Output output)
	{
		::obs_output_release(output);
	}

	void UnreferenceEncoder(Encoder encoder)
	{
		::obs_encoder_release(encoder);
	}
}
