#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/wrapped_pointer.hpp"

namespace vio::ffmpeg {

class av_frame final : public wrapped_pointer<AVFrame> {
public:
    [[nodiscard]] static av_result<av_frame> alloc() noexcept;
    [[nodiscard]] static av_frame eos() noexcept;

    av_frame(AVFrame* frame) noexcept;
    ~av_frame() noexcept;

    av_frame(const av_frame&) = delete;
    av_frame& operator=(const av_frame&) = delete;

    av_frame(av_frame&& other) noexcept;
    av_frame& operator=(av_frame&& other) noexcept;

    void unref() noexcept;
};

} // namespace vio::ffmpeg