#include <vio/ffmpeg/av_frame.hpp>

namespace vio::ffmpeg {

av_result<av_frame> av_frame::alloc() noexcept {
    AVFrame* frame = av_frame_alloc();
    if (!frame) {
        return std::unexpected(AVERROR(ENOMEM));
    }
    return av_frame(frame);
}

av_frame av_frame::eos() noexcept {
    return av_frame(nullptr);
}

av_frame::av_frame(AVFrame* frame) noexcept
    : m_frame(frame)
{}

av_frame::~av_frame() noexcept {
    av_frame_free(&m_frame);
}

av_frame::av_frame(av_frame&& other) noexcept
    : m_frame(other.m_frame)
{
    other.m_frame = nullptr;
}

av_frame& av_frame::operator=(av_frame&& other) noexcept {
    if (this != &other) {
        m_frame = other.m_frame;
        other.m_frame = nullptr;
    }
    return *this;
}

av_frame::operator AVFrame*() noexcept {
    return m_frame;
}

av_frame::operator const AVFrame*() const noexcept {
    return m_frame;
}

void av_frame::unref() noexcept {
    av_frame_unref(m_frame);
}

} // namespace vio::ffmpeg {