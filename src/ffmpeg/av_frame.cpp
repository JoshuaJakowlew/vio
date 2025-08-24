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
    : wrapped_pointer(frame)
{}

av_frame::~av_frame() noexcept {
    av_frame_free(&m_ptr);
}

av_frame::av_frame(av_frame&& other) noexcept
    : wrapped_pointer(other.m_ptr)
{
    other.m_ptr = nullptr;
}

av_frame& av_frame::operator=(av_frame&& other) noexcept {
    if (this != &other) {
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
    }
    return *this;
}

void av_frame::unref() noexcept {
    av_frame_unref(m_ptr);
}

} // namespace vio::ffmpeg {