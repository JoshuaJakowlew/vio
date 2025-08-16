#pragma once

#include <ranges>
#include <span>

extern "C" {
#include <libavformat/avformat.h>
}

#include <spdlog/spdlog.h>

#include "vio/ffmpeg/av_error.hpp"
#include "vio/ffmpeg/av_stream.hpp"
#include "vio/ffmpeg/av_packet.hpp"

namespace vio::ffmpeg {

namespace rg = std::ranges;
namespace vw = rg::views;

class av_format final {
public:
    [[nodiscard]] static av_result<av_format> open_url(const std::string& url) noexcept;

    // format_ctx must be valid
    av_format(AVFormatContext* format_ctx) noexcept;
    ~av_format() noexcept;

    av_format(const av_format&) = delete;
    av_format& operator=(const av_format&) = delete;

    av_format(av_format&& other) noexcept;
    av_format& operator=(av_format&& other) noexcept;

    bool find_stream_info() noexcept;

    auto video_streams() noexcept {
        std::span<AVStream*> streams(m_ctx->streams, m_ctx->nb_streams);
        return streams
            | vw::transform([](AVStream* s) { return av_stream(s); })
            | vw::filter([](av_stream s) { return s.is_video(); });
    }

    av_error read_frame(av_packet& packet) noexcept;
private:
    AVFormatContext* m_ctx;
};

} // namespace vio::ffmpeg