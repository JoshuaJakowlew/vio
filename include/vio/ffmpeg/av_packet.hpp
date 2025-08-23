#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {
    class av_packet {
    public:
        [[nodiscard]] static av_result<av_packet> alloc() noexcept;
        [[nodiscard]] static av_packet eos() noexcept;

        av_packet(AVPacket* packet) noexcept;
        ~av_packet() noexcept;

        av_packet(const av_packet&) = delete;
        av_packet& operator=(const av_packet&) = delete;

        av_packet(av_packet&& other) noexcept;
        av_packet& operator=(av_packet&& other) noexcept;

        [[nodiscard]] operator AVPacket*() noexcept;
        [[nodiscard]] operator const AVPacket*() const noexcept;

        [[nodiscard]] AVPacket* operator->() noexcept
        {
            return m_packet;
        }

        [[nodiscard]] const AVPacket* operator->() const noexcept
        {
            return m_packet;
        }

        void unref() noexcept;

        void rescale_ts(AVRational src, AVRational dst) noexcept {
            av_packet_rescale_ts(m_packet, src, dst);
        }
    private:
        AVPacket* m_packet;
    };
} // namespace vio::ffmpeg