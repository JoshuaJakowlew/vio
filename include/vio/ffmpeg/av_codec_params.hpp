#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

namespace vio::ffmpeg {
    class av_codec;

    // TODO free in destructor
    class av_codec_params {
    public:
        av_codec_params(AVCodecParameters* params) noexcept;

        [[nodiscard]] operator AVCodecParameters*() noexcept;
        [[nodiscard]] operator const AVCodecParameters*() const noexcept;
    private:
        AVCodecParameters* m_params;
    };
} // namespace vio::ffmpeg