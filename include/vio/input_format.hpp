#pragma once

#include "vio/ffmpeg/av_format.hpp"
#include <utility>

namespace vio {

class packet_ref {
public:
    packet_ref(ffmpeg::av_packet * packet) noexcept
        : m_packet_ref(packet)
    {}

    packet_ref(const packet_ref &) = delete;
    packet_ref & operator=(const packet_ref &) = delete;

    packet_ref(packet_ref && other) noexcept
        : m_packet_ref(std::exchange(other.m_packet_ref, nullptr))
    {}

    packet_ref & operator=(packet_ref && other) noexcept {
        if (this != &other) {
            m_packet_ref = std::exchange(other.m_packet_ref, nullptr);
        }
        return *this;
    }

    ~packet_ref() {
        if (m_packet_ref) {
            m_packet_ref->unref();
        }
    }

    operator bool() const noexcept {
        return m_packet_ref != nullptr;
    }

    template <typename Self>
    auto && value(this Self && self) noexcept {
        return std::forward_like<Self>(*self.m_packet_ref);
    }

    template <typename Self>
    auto operator->(this Self && self) noexcept {
        return std::forward_like<Self>(*self.m_packet_ref).operator->();
    }
private:
    ffmpeg::av_packet *m_packet_ref{nullptr};
};

static_assert(std::is_same_v<decltype(std::declval<packet_ref &>().value()), ffmpeg::av_packet &>);
static_assert(std::is_same_v<decltype(std::declval<packet_ref const &>().value()), ffmpeg::av_packet const &>);
static_assert(std::is_same_v<decltype(std::declval<packet_ref &&>().value()), ffmpeg::av_packet &&>);
static_assert(std::is_same_v<decltype(std::declval<packet_ref const &&>().value()), ffmpeg::av_packet const &&>);

class input_format {
public:
    // TODO: return result-like type
    [[nodiscard]] static input_format from_url(const std::string & url) noexcept {
        auto format = ffmpeg::av_format::open_url(url).value();
        return input_format(std::move(format));
    }

    input_format(ffmpeg::av_format && format)
        : m_format(std::move(format))
    {}

    ~input_format() {
        SPDLOG_TRACE("Close input");
        m_format.close_input();
    }

    bool open() {
        if (!m_format.find_stream_info()) {
            SPDLOG_ERROR("failed to find stream info");
            return false;
        }

        auto video_streams = m_format.video_streams();
        if (video_streams.empty()) {
            SPDLOG_ERROR("no video streams found");
            return false;
        }
        m_stream = video_streams.front();

        auto packet = ffmpeg::av_packet::alloc();
        if (!packet) {
            SPDLOG_ERROR("failed to alloc packet: {}", static_cast<std::string>(packet.error()));
            return false;
        }
        m_packet = *std::move(packet);

        return true;
    }

    packet_ref read() {
        while (!m_format.read_frame(m_packet)) {
            if (m_packet->stream_index == m_stream->index) {
                return &m_packet; // return packet_ref if this is good packet. will be unrefed in destructor of packet_ref
            }
            m_packet.unref(); // unref packet if it is not good
        }
        return nullptr;
    }

    template<typename Self>
    [[nodiscard]] auto && format(this Self && self) noexcept {
        return std::forward_like<Self>(self.m_format);
    }

    template<typename Self>
    [[nodiscard]] auto && stream(this Self && self) noexcept {
        return std::forward_like<Self>(self.m_stream);
    }

    template<typename Self>
    [[nodiscard]] auto && packet(this Self && self) noexcept {
        return std::forward_like<Self>(self.m_packet);
    }
private:
    ffmpeg::av_format m_format;
    ffmpeg::av_stream m_stream{nullptr};
    ffmpeg::av_packet m_packet{nullptr};
};

} // namespace vio