#pragma once

#include "vio/ffmpeg/av_codec.hpp"
#include "vio/ffmpeg/av_stream.hpp"
#include "vio/ffmpeg/av_frame.hpp"
#include "vio/ffmpeg/av_packet.hpp"

namespace vio {

    class frame_ref {
        public:
            frame_ref(ffmpeg::av_frame * packet) noexcept
                : m_frame_ref(packet)
            {}
        
            frame_ref(const frame_ref &) = delete;
            frame_ref & operator=(const frame_ref &) = delete;
        
            frame_ref(frame_ref && other) noexcept
                : m_frame_ref(std::exchange(other.m_frame_ref, nullptr))
            {}
        
            frame_ref & operator=(frame_ref && other) noexcept {
                if (this != &other) {
                    m_frame_ref = std::exchange(other.m_frame_ref, nullptr);
                }
                return *this;
            }
        
            ~frame_ref() {
                if (m_frame_ref) {
                    m_frame_ref->unref();
                }
            }
        
            operator bool() const noexcept {
                return m_frame_ref != nullptr;
            }
        
            template <typename Self>
            auto && value(this Self && self) noexcept {
                return std::forward_like<Self>(*self.m_frame_ref);
            }

            template <typename Self>
            auto operator->(this Self && self) noexcept {
                return std::forward_like<Self>(*self.m_frame_ref).operator->();
            }
        private:
            ffmpeg::av_frame *m_frame_ref{nullptr};
        };

        static_assert(std::is_same_v<decltype(std::declval<frame_ref &>().value()), ffmpeg::av_frame &>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref const &>().value()), ffmpeg::av_frame const &>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref &&>().value()), ffmpeg::av_frame &&>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref const &&>().value()), ffmpeg::av_frame const &&>);

        static_assert(std::is_same_v<decltype(std::declval<frame_ref &>().operator->()), AVFrame *>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref const &>().operator->()), const AVFrame *>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref &&>().operator->()), AVFrame *>);
        static_assert(std::is_same_v<decltype(std::declval<frame_ref const &&>().operator->()), const AVFrame *>);

class decoder {
public:
    [[nodiscard]] static decoder name(const std::string & codec_name) noexcept {
        auto codec_info = ffmpeg::av_codec_info::find_decoder(codec_name).value();
        return decoder(std::move(codec_info));
    }

    decoder(ffmpeg::av_codec_info && codec_info) noexcept
        : m_codec_info(std::move(codec_info))
    {}

    ~decoder() {
        if (is_open()) {
            close();
        }
    }

    // TODO: handle errors
    bool open(ffmpeg::av_stream const & stream) {
        auto decoder = ffmpeg::av_codec::alloc(m_codec_info).value();
        decoder.set_params(stream->codecpar);
        decoder.open(m_codec_info);
        m_codec = std::move(decoder);
        
        m_frame = ffmpeg::av_frame::alloc().value();

        return true;
    }

    ffmpeg::av_error decode_packet(ffmpeg::av_packet const & packet) noexcept {
        return m_codec.push(packet);
    }

    frame_ref receive_frame() noexcept {
        if (!m_codec.receive(m_frame)) {
            return frame_ref(&m_frame);
        }
        return nullptr;
    }

    // TODO: need to implement iterator range
    void decode_with(ffmpeg::av_packet const & packet, auto&& callback) {
        m_codec.push(packet);
        while (!m_codec.receive(m_frame)) {
            callback(m_frame);
            m_frame.unref();
        }
    }

    bool is_open() const noexcept {
        return m_codec && m_frame;
    }

    void close() {
        if (is_open()) {
            decode_with(vio::ffmpeg::av_packet::eos(), [&](vio::ffmpeg::av_frame& frame) {});
        }
    }

private:
    ffmpeg::av_codec_info m_codec_info;
    ffmpeg::av_codec m_codec{nullptr};
    ffmpeg::av_frame m_frame{nullptr};
};

} // namespace vio