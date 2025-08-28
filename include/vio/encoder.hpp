#pragma once

#include "vio/ffmpeg/av_codec.hpp"
#include "vio/ffmpeg/av_stream.hpp"
#include "vio/ffmpeg/av_frame.hpp"
#include "vio/ffmpeg/av_packet.hpp"
#include "vio/input_format.hpp"

namespace vio {

class encoder {
public:
    [[nodiscard]] static encoder name(const std::string & codec_name) noexcept {
        auto codec_info = ffmpeg::av_codec_info::find_encoder(codec_name).value();
        return encoder(std::move(codec_info));
    }

    encoder(ffmpeg::av_codec_info && codec_info) noexcept
        : m_codec_info(std::move(codec_info))
    {}

    ~encoder() {
        if (is_open()) {
            close();
        }
    }

    bool open(ffmpeg::av_stream const & stream) {
        auto encoder = ffmpeg::av_codec::alloc(m_codec_info).value();
        
        encoder.set_params(stream->codecpar);
        
        // TODO: move this to params setter
        constexpr int fps = 10;
        encoder->time_base = (AVRational){1, fps};
        encoder->framerate = (AVRational){fps, 1};
        encoder->max_b_frames = 0;
        encoder->bit_rate = 15'000'000;
        // encoder->gop_size = 10;
        encoder->flags |= AV_CODEC_FLAG_GLOBAL_HEADER; // needed for h264

        encoder.open(m_codec_info);
        m_codec = std::move(encoder);

        m_packet = ffmpeg::av_packet::alloc().value();

        return true;
    }

    ffmpeg::av_error encode_frame(ffmpeg::av_frame const & frame) noexcept {
        return m_codec.push(frame);
    }

    packet_ref receive_packet() noexcept {
        if (!m_codec.receive(m_packet)) {
            return packet_ref(&m_packet);
        }
        return nullptr;
    }

    // TODO: need to implement iterator range
    void encode_with(ffmpeg::av_frame const & frame, auto&& callback) {
        m_codec.push(frame);
        while (!m_codec.receive(m_packet)) {
            callback(m_packet);
            m_packet.unref();
        }
    }

    bool is_open() const noexcept {
        return m_codec && m_packet;
    }

    void close() {
        if (is_open()) {
            encode_with(vio::ffmpeg::av_frame::eos(), [&](vio::ffmpeg::av_packet& packet) {});
        }
    }

    ffmpeg::av_codec_params parameters() noexcept {
        return m_codec.parameters().value();
    }

// private:

    ffmpeg::av_codec_info m_codec_info;
    ffmpeg::av_codec m_codec{nullptr};
    ffmpeg::av_packet m_packet{nullptr};
};

} // namespace vio