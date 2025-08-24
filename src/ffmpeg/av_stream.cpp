#include <vio/ffmpeg/av_stream.hpp>

namespace vio::ffmpeg {

av_stream::av_stream(AVStream* stream) noexcept
    : wrapped_pointer(stream)
{}

av_stream::operator AVStream*() noexcept {
    return m_ptr;
}

av_stream::operator const AVStream*() const noexcept {
    return m_ptr;
}

bool av_stream::is_video() const noexcept {
    return m_ptr->codecpar->codec_type == AVMediaType::AVMEDIA_TYPE_VIDEO;
}

bool av_stream::is_audio() const noexcept {
    return m_ptr->codecpar->codec_type == AVMediaType::AVMEDIA_TYPE_AUDIO;
}

} // namespace vio::ffmpeg {