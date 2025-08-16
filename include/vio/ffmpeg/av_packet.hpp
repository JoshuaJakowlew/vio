#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {
    class av_packet {
    public:
        [[nodiscard]] static av_result<av_packet> alloc() noexcept {
            AVPacket* packet = av_packet_alloc();
            if (!packet) {
                return std::unexpected(AVERROR(ENOMEM));
            }
            return av_packet(packet);
        }

        [[nodiscard]] static av_packet eos() noexcept {
            return av_packet(nullptr);
        }

        av_packet(AVPacket* packet) noexcept
            : m_packet(packet)
        {}

        ~av_packet() noexcept {
            av_packet_free(&m_packet);
        }

        av_packet(const av_packet&) = delete;
        av_packet& operator=(const av_packet&) = delete;

        av_packet(av_packet&& other) noexcept
            : m_packet(other.m_packet)
        {
            other.m_packet = nullptr;
        }

        av_packet& operator=(av_packet&& other) noexcept {
            if (this != &other) {
                m_packet = other.m_packet;
                other.m_packet = nullptr;
            }
            return *this;
        }

        [[nodiscard]] operator AVPacket*() noexcept {
            return m_packet;
        }

        [[nodiscard]] operator const AVPacket*() const noexcept {
            return m_packet;
        }

        void unref() noexcept {
            av_packet_unref(m_packet);
        }
    private:
        AVPacket* m_packet;
    };
} // namespace vio::ffmpeg