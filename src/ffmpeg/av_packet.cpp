#include <vio/ffmpeg/av_packet.hpp>

namespace vio::ffmpeg {

av_result<av_packet> av_packet::alloc() noexcept {
    AVPacket* packet = av_packet_alloc();
    if (!packet) {
        return std::unexpected(AVERROR(ENOMEM));
    }
    return av_packet(packet);
}

av_packet av_packet::eos() noexcept {
    return av_packet(nullptr);
}

av_packet::av_packet(AVPacket* packet) noexcept
    : wrapped_pointer(packet)
{}

av_packet::~av_packet() noexcept {
    av_packet_free(&m_ptr);
}

av_packet::av_packet(av_packet&& other) noexcept
    : wrapped_pointer(other.m_ptr)
{
    other.m_ptr = nullptr;
}

av_packet& av_packet::operator=(av_packet&& other) noexcept {
    if (this != &other) {
        m_ptr = other.m_ptr;
        other.m_ptr = nullptr;
    }
    return *this;
}

void av_packet::unref() noexcept {
    av_packet_unref(m_ptr);
}

} // namespace vio::ffmpeg {