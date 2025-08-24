#pragma once

extern "C" {
#include <libavcodec/avcodec.h>
}

#include "vio/ffmpeg/wrapped_pointer.hpp"

namespace vio::ffmpeg {
    class av_codec;

    // TODO free in destructor
    class av_codec_params final : public wrapped_pointer<AVCodecParameters> {
    public:
        av_codec_params(AVCodecParameters* params) noexcept;
    };
} // namespace vio::ffmpeg