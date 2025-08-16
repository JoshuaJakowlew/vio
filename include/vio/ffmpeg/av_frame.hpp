#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {

class av_frame {
public:
    [[nodiscard]] static av_result<av_frame> alloc() noexcept {
        AVFrame* frame = av_frame_alloc();
        if (!frame) {
            return std::unexpected(AVERROR(ENOMEM));
        }
        return av_frame(frame);
    }

    av_frame(AVFrame* frame) noexcept
        : m_frame(frame)
    {}

    ~av_frame() noexcept {
        av_frame_free(&m_frame);
    }

    av_frame(const av_frame&) = delete;
    av_frame& operator=(const av_frame&) = delete;

    av_frame(av_frame&& other) noexcept
        : m_frame(other.m_frame)
    {
        other.m_frame = nullptr;
    }

    av_frame& operator=(av_frame&& other) noexcept {
        if (this != &other) {
            m_frame = other.m_frame;
            other.m_frame = nullptr;
        }
        return *this;
    }

    [[nodiscard]] operator AVFrame*() noexcept {
        return m_frame;
    }

    [[nodiscard]] operator const AVFrame*() const noexcept {
        return m_frame;
    }

    void unref() noexcept {
        av_frame_unref(m_frame);
    }
private:
    AVFrame* m_frame;
};

} // namespace vio::ffmpeg