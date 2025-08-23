#include <vio/ffmpeg/av_format.hpp>

namespace vio::ffmpeg {

av_result<av_format> av_format::open_url(const std::string& url) noexcept {
    AVFormatContext* format_ctx{nullptr};
    if (const av_error err = avformat_open_input(&format_ctx, url.c_str(), nullptr, nullptr); err) {
        return std::unexpected(err);
    }

    return av_format(format_ctx);
}

av_format::av_format(AVFormatContext* format_ctx) noexcept
    : m_ctx(format_ctx)
{}

av_format::~av_format() noexcept {
    avformat_free_context(m_ctx);
    SPDLOG_INFO("av_format closed");
}

av_format::av_format(av_format&& other) noexcept
    : m_ctx(other.m_ctx)
{
    other.m_ctx = nullptr;
}

av_format& av_format::operator=(av_format&& other) noexcept {
    if (this != &other) {
        m_ctx = other.m_ctx;
        other.m_ctx = nullptr;
    }
    return *this;
}

bool av_format::find_stream_info() noexcept {
    return avformat_find_stream_info(m_ctx, nullptr) >= 0;
}

av_error av_format::read_frame(av_packet& packet) noexcept {
    return av_read_frame(m_ctx, packet);
}

} // namespace vio::ffmpeg {