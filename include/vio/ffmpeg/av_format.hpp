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
    [[nodiscard]] static av_result<av_format> open_url(const std::string& url) noexcept {
        AVFormatContext* format_ctx{nullptr};
        if (const av_error err = avformat_open_input(&format_ctx, url.c_str(), nullptr, nullptr); err) {
            return std::unexpected(err);
        }

        return av_format(format_ctx);
    }

    // format_ctx must be valid
    av_format(AVFormatContext* format_ctx) noexcept
        : m_ctx(format_ctx)
    {}

    av_format(const av_format&) = delete;
    av_format& operator=(const av_format&) = delete;

    av_format(av_format&& other) noexcept
        : m_ctx(other.m_ctx)
    {
        other.m_ctx = nullptr;
    }
    av_format& operator=(av_format&& other) noexcept {
        if (this != &other) {
            m_ctx = other.m_ctx;
            other.m_ctx = nullptr;
        }
        return *this;
    }

    ~av_format() noexcept {
        avformat_close_input(&m_ctx);
        SPDLOG_INFO("av_format closed");
    }

    bool find_stream_info() noexcept {
        return avformat_find_stream_info(m_ctx, nullptr) >= 0;
    }

    auto video_streams() noexcept {
        std::span<AVStream*> streams(m_ctx->streams, m_ctx->nb_streams);
        return streams
            | vw::transform([](AVStream* s) { return av_stream(s); })
            | vw::filter([](av_stream s) { return s.is_video(); });
    }

    av_error read_frame(av_packet& packet) noexcept {
        return av_read_frame(m_ctx, packet);
    }

private:
    AVFormatContext* m_ctx;
};

} // namespace vio::ffmpeg