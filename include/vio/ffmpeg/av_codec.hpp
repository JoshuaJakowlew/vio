#pragma once

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/av_codec_info.hpp"
#include "vio/ffmpeg/av_codec_params.hpp"
#include "vio/ffmpeg/av_packet.hpp"
#include "vio/ffmpeg/av_frame.hpp"

namespace vio::ffmpeg {
    class av_codec {
    public:
        [[nodiscard]] static av_result<av_codec> alloc(av_codec_info codec_info) noexcept;

        av_codec(AVCodecContext* codec_ctx) noexcept;
        ~av_codec() noexcept;

        av_codec(const av_codec&) = delete;
        av_codec& operator=(const av_codec&) = delete;

        av_codec(av_codec&& other) noexcept;
        av_codec& operator=(av_codec&& other) noexcept;

        [[nodiscard]] operator AVCodecContext*() noexcept;

        av_error set_params(av_codec_params params) noexcept;
        av_error open(av_codec_info codec_info) noexcept;

        av_error push(av_packet const & packet) noexcept;
        av_error push(av_frame const & frame) noexcept;
        
        av_error receive(av_packet& packet) noexcept;
        av_error receive(av_frame& frame) noexcept;

        av_result<av_codec_params> parameters() {
            av_codec_params params(avcodec_parameters_alloc()); // FIXME         
            if (const auto err = avcodec_parameters_from_context(params, m_codec_ctx); err) {
                return std::unexpected(av_error{err});
            }
            return params;
        }
    private:
        AVCodecContext* m_codec_ctx;
    };
} // namespace vio::ffmpeg