#pragma once

#include "Core/OBS.hpp"

#include <Containers/Scoped.hpp>

#include <span>

namespace ogg::obs
{
	class Data;
	class Calldata;

	class Video;
	class Audio;

	class Source;

	class SourceType;
	class OutputType;
	class EncoderType;

	using core::ScaleType;

	using core::VideoInfo;
	using core::AudioInfo;

	using core::SpeakerLayout;

	using core::VideoFormat;
	using core::VideoRangeType;
	using core::VideoColorSpace;

	struct PluginInfo
	{
		std::string_view m_DataPath;
		std::string_view m_LibraryPath;
	};

	struct StartupInfo
	{
		VideoInfo m_VideoInfo;
		AudioInfo m_AudioInfo;

		std::string_view m_Locale;

		std::span<PluginInfo> m_Plugins;
	};

	class OBS
	{
	public:
		OBS() = default;

	public:
		OBS(OBS&& rhs) = delete;
		OBS(const OBS& rhs) = delete;

	public:
		~OBS() noexcept;

	public:
		OBS& operator=(OBS&& rhs) = delete;
		OBS& operator=(const OBS& rhs) = delete;

	public:
		static const OBS& GetInstance();

	public:
		static bool CreateInstance(const StartupInfo& info, const std::string_view& videoBackendPath);

	public:
		Scoped<Data> CreateData() const;

	public:
		Scoped<Calldata> CreateCalldata() const;

	public:
		Video GetMainVideo() const;
		Audio GetMainAudio() const;

	public:
		std::optional<AudioInfo> GetAudioInfo() const;

	public:
		bool SetVideoInfo(const VideoInfo& info) const;
		bool SetAudioInfo(const AudioInfo& info) const;

	public:
		SourceType RetrieveSourceType(const std::string_view& id) const;
		OutputType RetrieveOutputType(const std::string_view& id) const;
		EncoderType RetrieveEncoderType(const std::string_view& id) const;

	public:
		void ClearOutputSource(uint32_t channel) const;
		void SetOutputSource(uint32_t channel, const Source& source) const;

	private:
		static OBS s_Instance;
	};
}
