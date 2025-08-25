#pragma once

extern "C" {
#include <libavformat/avformat.h>
}

#include <spdlog/spdlog.h>

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/av_codec_params.hpp"
#include "vio/ffmpeg/wrapped_pointer.hpp"

namespace vio::ffmpeg {

class av_stream final : public wrapped_pointer<AVStream> {
public:
    av_stream(AVStream* stream) noexcept;

    [[nodiscard]] operator AVStream*() noexcept;
    [[nodiscard]] operator const AVStream*() const noexcept;

    [[nodiscard]] bool is_video() const noexcept;
    [[nodiscard]] bool is_audio() const noexcept;

    av_error set_params(av_codec_params const & params) noexcept {
        SPDLOG_INFO("m_ptr->codecpar: {}", (uintptr_t)m_ptr);
        return avcodec_parameters_copy(m_ptr->codecpar, params);
    }
};

} // namespace vio::ffmpeg