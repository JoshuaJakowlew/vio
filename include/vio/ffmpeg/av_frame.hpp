#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {

class av_frame {
public:
    [[nodiscard]] static av_result<av_frame> alloc() noexcept;

    av_frame(AVFrame* frame) noexcept;
    ~av_frame() noexcept;

    av_frame(const av_frame&) = delete;
    av_frame& operator=(const av_frame&) = delete;

    av_frame(av_frame&& other) noexcept;
    av_frame& operator=(av_frame&& other) noexcept;

    [[nodiscard]] operator AVFrame*() noexcept;
    [[nodiscard]] operator const AVFrame*() const noexcept;

    void unref() noexcept;
private:
    AVFrame* m_frame;
};

} // namespace vio::ffmpeg