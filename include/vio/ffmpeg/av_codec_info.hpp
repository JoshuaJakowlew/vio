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
    [[nodiscard]] static av_result<av_codec_info> find_decoder(const std::string& name) noexcept;
    [[nodiscard]] static av_result<av_codec_info> find_decoder(AVCodecID codec_id) noexcept;

    [[nodiscard]] static av_result<av_codec_info> find_encoder(const std::string& name) noexcept;
    [[nodiscard]] static av_result<av_codec_info> find_encoder(AVCodecID codec_id) noexcept;

    av_codec_info(const AVCodec* codec) noexcept;

    [[nodiscard]] operator const AVCodec*() const noexcept;
private:
    const AVCodec* m_codec;
};
    
} // namespace vio::ffmpeg