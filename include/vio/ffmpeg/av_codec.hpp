#pragma once

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/av_codec_info.hpp"
#include "vio/ffmpeg/av_codec_params.hpp"
#include "vio/ffmpeg/av_packet.hpp"
#include "vio/ffmpeg/av_frame.hpp"

namespace vio::ffmpeg {
    class av_codec {
    public:
        [[nodiscard]] static av_result<av_codec> alloc(av_codec_info codec_info) noexcept
        {
            AVCodecContext* codec_ctx = avcodec_alloc_context3(codec_info);
            if (!codec_ctx) {
                return std::unexpected(AVERROR(ENOMEM));
            }

            return av_codec(codec_ctx);
        }

        av_codec(AVCodecContext* codec_ctx) noexcept
            : m_codec_ctx(codec_ctx)
        {}

        ~av_codec() noexcept {
            avcodec_free_context(&m_codec_ctx);
        }

        av_codec(const av_codec&) = delete;
        av_codec& operator=(const av_codec&) = delete;

        av_codec(av_codec&& other) noexcept
            : m_codec_ctx(other.m_codec_ctx)
        {
            other.m_codec_ctx = nullptr;
        }
        
        av_codec& operator=(av_codec&& other) noexcept {
            if (this != &other) {
                m_codec_ctx = other.m_codec_ctx;
                other.m_codec_ctx = nullptr;
            }
            return *this;
        }

        [[nodiscard]] operator AVCodecContext*() noexcept {
            return m_codec_ctx;
        }

        av_error set_params(av_codec_params params) noexcept {
            return avcodec_parameters_to_context(m_codec_ctx, params);
        }

        av_error open(av_codec_info codec_info) noexcept {
            return avcodec_open2(m_codec_ctx, codec_info, nullptr);
        }

        av_error push_packet(av_packet const & packet) noexcept {
            return avcodec_send_packet(m_codec_ctx, packet);
        }

        av_error receive_packet(av_packet& packet) noexcept {
            return avcodec_receive_packet(m_codec_ctx, packet);
        }

        av_error push_frame(av_frame const & frame) noexcept {
            return avcodec_send_frame(m_codec_ctx, frame);
        }

        av_error receive_frame(av_frame& frame) noexcept {
            return avcodec_receive_frame(m_codec_ctx, frame);
        }
    private:
        AVCodecContext* m_codec_ctx;
    };
} // namespace vio::ffmpeg