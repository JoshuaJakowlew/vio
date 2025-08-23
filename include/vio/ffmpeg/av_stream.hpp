#pragma once

extern "C" {
#include <libavformat/avformat.h>
}

#include <spdlog/spdlog.h>

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/av_codec_params.hpp"

namespace vio::ffmpeg {

class av_stream final {
public:
    av_stream(AVStream* stream) noexcept;

    [[nodiscard]] operator AVStream*() noexcept;
    [[nodiscard]] operator const AVStream*() const noexcept;

    [[nodiscard]] bool is_video() const noexcept;
    [[nodiscard]] bool is_audio() const noexcept;

    av_error set_params(av_codec_params params) noexcept {
        SPDLOG_INFO("m_stream->codecpar: {}", (uintptr_t)m_stream);
        return avcodec_parameters_copy(m_stream->codecpar, params);
    }
private:
    AVStream* m_stream;
};

} // namespace vio::ffmpeg