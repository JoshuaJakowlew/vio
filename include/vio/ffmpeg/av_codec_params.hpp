#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

namespace vio::ffmpeg {
    class av_codec_params {
    public:
        av_codec_params(AVCodecParameters* params) noexcept
            : m_params(params)
        {}
    
        [[nodiscard]] operator const AVCodecParameters*() const noexcept {
            return m_params;
        }
    private:
        AVCodecParameters* m_params;
    };
} // namespace vio::ffmpeg