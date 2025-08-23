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
#include "vio/ffmpeg/av_codec_info.hpp"

namespace vio::ffmpeg {

namespace rg = std::ranges;
namespace vw = rg::views;

class av_format final {
public:
    [[nodiscard]] static av_result<av_format> open_url(const std::string& url) noexcept;

    [[nodiscard]] static av_result<av_format> alloc_output_format(std::string const & format_name) noexcept {
        AVFormatContext* ctx;
        if (const av_error err = avformat_alloc_output_context2(
            &ctx,
            nullptr,
            format_name.c_str(),
            nullptr
        ); err) {
            return std::unexpected(err);
        }
    
        return av_format(ctx);
    }

    // format_ctx must be valid
    av_format(AVFormatContext* format_ctx) noexcept;
    ~av_format() noexcept;

    av_format(const av_format&) = delete;
    av_format& operator=(const av_format&) = delete;

    av_format(av_format&& other) noexcept;
    av_format& operator=(av_format&& other) noexcept;

    [[nodiscard]] operator AVFormatContext *() noexcept {
        return m_ctx;
    }

    bool find_stream_info() noexcept;

    av_result<av_stream> new_stream() noexcept {
        if (AVStream *stream = avformat_new_stream(m_ctx, nullptr); stream) {
            stream->id = m_ctx->nb_streams - 1;
            return stream;
        }
        return std::unexpected(av_error{AVERROR_STREAM_NOT_FOUND});
    }

    auto video_streams() noexcept {
        std::span<AVStream*> streams(m_ctx->streams, m_ctx->nb_streams);
        return streams
            | vw::transform([](AVStream* s) { return av_stream(s); })
            | vw::filter([](av_stream s) { return s.is_video(); });
    }

    av_error read_frame(av_packet& packet) noexcept;
    av_error write_frame(av_packet & packet) noexcept {
        return av_interleaved_write_frame(m_ctx, packet);
    }

    void close_input() {
        avformat_close_input(&m_ctx);
    }

    av_error open_output(std::string const & url) noexcept {
        return avio_open(&m_ctx->pb, url.c_str(), AVIO_FLAG_WRITE);
    }

    av_error close_output() noexcept {
        return avio_closep(&m_ctx->pb);
    }

    av_error write_header() {
        return avformat_write_header(m_ctx, nullptr);
    }

    av_error write_trailer() {
        return av_write_trailer(m_ctx);
    }
private:
    AVFormatContext* m_ctx;
};

} // namespace vio::ffmpeg