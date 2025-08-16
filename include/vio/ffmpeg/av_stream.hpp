#pragma once

extern "C" {
#include <libavformat/avformat.h>
}

#include <spdlog/spdlog.h>

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {

class av_stream final {
public:
    av_stream(AVStream* stream) noexcept
        : m_stream(stream)
    {}

    [[nodiscard]] operator AVStream*() noexcept {
        return m_stream;
    }

    [[nodiscard]] operator const AVStream*() const noexcept {
        return m_stream;
    }

    [[nodiscard]] bool is_video() const noexcept {
        return m_stream->codecpar->codec_type == AVMediaType::AVMEDIA_TYPE_VIDEO;
    }

    [[nodiscard]] bool is_audio() const noexcept {
        return m_stream->codecpar->codec_type == AVMediaType::AVMEDIA_TYPE_AUDIO;
    }
private:
    AVStream* m_stream;
};

} // namespace vio::ffmpeg