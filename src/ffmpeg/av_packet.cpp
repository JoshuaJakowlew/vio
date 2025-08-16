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
    : m_packet(packet)
{}

av_packet::~av_packet() noexcept {
    av_packet_free(&m_packet);
}

av_packet::av_packet(av_packet&& other) noexcept
    : m_packet(other.m_packet)
{
    other.m_packet = nullptr;
}

av_packet& av_packet::operator=(av_packet&& other) noexcept {
    if (this != &other) {
        m_packet = other.m_packet;
        other.m_packet = nullptr;
    }
    return *this;
}

av_packet::operator AVPacket*() noexcept {
    return m_packet;
}

av_packet::operator const AVPacket*() const noexcept {
    return m_packet;
}

void av_packet::unref() noexcept {
    av_packet_unref(m_packet);
}

} // namespace vio::ffmpeg {