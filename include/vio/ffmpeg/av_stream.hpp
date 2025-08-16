#pragma once

extern "C" {
#include <libavformat/avformat.h>
}

#include <spdlog/spdlog.h>

#include "vio/ffmpeg/av_error.hpp"

namespace vio::ffmpeg {

class av_stream final {
public:
    av_stream(AVStream* stream) noexcept;

    [[nodiscard]] operator AVStream*() noexcept;
    [[nodiscard]] operator const AVStream*() const noexcept;

    [[nodiscard]] bool is_video() const noexcept;
    [[nodiscard]] bool is_audio() const noexcept;
private:
    AVStream* m_stream;
};

} // namespace vio::ffmpeg