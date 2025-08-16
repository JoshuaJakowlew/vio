#pragma once

#include <string>
#include <expected>

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {

class av_codec_info {
public:
    [[nodiscard]] static av_result<av_codec_info> find_decoder(const std::string& name) noexcept {
        const AVCodec* codec = avcodec_find_decoder_by_name(name.c_str());
        if (!codec) {
            return std::unexpected(av_error{AVERROR_DECODER_NOT_FOUND});
        }
        return av_codec_info(codec);
    }

    [[nodiscard]] static av_result<av_codec_info> find_decoder(AVCodecID codec_id) noexcept {
        const AVCodec* codec = avcodec_find_decoder(codec_id);
        if (!codec) {
            return std::unexpected(av_error{AVERROR_DECODER_NOT_FOUND});
        }
        return av_codec_info(codec);
    }

    [[nodiscard]] static av_result<av_codec_info> find_encoder(const std::string& name) noexcept {
        const AVCodec* codec = avcodec_find_encoder_by_name(name.c_str());
        if (!codec) {
            return std::unexpected(av_error{AVERROR_ENCODER_NOT_FOUND});
        }
        return av_codec_info(codec);
    }

    [[nodiscard]] static av_result<av_codec_info> find_encoder(AVCodecID codec_id) noexcept {
        const AVCodec* codec = avcodec_find_encoder(codec_id);
        if (!codec) {
            return std::unexpected(av_error{AVERROR_ENCODER_NOT_FOUND});
        }
        return av_codec_info(codec);
    }

    av_codec_info(const AVCodec* codec) noexcept
        : m_codec(codec)
    {}

    [[nodiscard]] operator const AVCodec*() const noexcept {
        return m_codec;
    }
private:
    const AVCodec* m_codec;
};
    
} // namespace vio::ffmpeg