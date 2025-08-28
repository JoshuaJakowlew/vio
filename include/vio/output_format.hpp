#pragma once

#include "vio/ffmpeg/av_format.hpp"

namespace vio {

class output_format final {
public:
    // TODO: return result-like type
    [[nodiscard]] static output_format name(const std::string & format_name) noexcept {
        auto format = ffmpeg::av_format::alloc_output_format(format_name).value();
        return output_format(std::move(format));
    }

    output_format(ffmpeg::av_format && format)
        : m_format(std::move(format))
    {}

    ~output_format() {
        if (is_open()) {
            close();
        }
    }

    bool open(std::string const & url, ffmpeg::av_codec_params const & params, bool global_header = true) {
        auto stream = m_format.new_stream();
        if (!stream) {
            SPDLOG_ERROR("failed to create stream");
            return false;
        }

        if (const auto err = stream->set_params(params); err) {
            SPDLOG_ERROR("failed to set params: {}", static_cast<std::string>(err));
            return false;
        }

        m_stream = *std::move(stream);

        if (const auto err = m_format.open_output(url); err) {
            SPDLOG_ERROR("failed to open output: {}", static_cast<std::string>(err));
            return false;
        }

        if (const auto err = m_format.write_header(); err) {
            SPDLOG_ERROR("failed to write header: {}", static_cast<std::string>(err));
            return false;
        }

        return true;
    }

    bool is_open() const {
        return m_format && m_stream;
    }

    ffmpeg::av_error write(ffmpeg::av_packet & packet) {
        return m_format.write_frame(packet);
    }

    void close() {
        m_format.write_trailer();
        m_format.close_output();
    }

    bool global_header() const {
        return m_format->oformat->flags & AVFMT_GLOBALHEADER;
    }

    template<typename Self>
    [[nodiscard]] auto && stream(this Self && self) noexcept {
        return std::forward_like<Self>(self.m_stream);
    }

    template<typename Self>
    [[nodiscard]] auto && format(this Self && self) noexcept {
        return std::forward_like<Self>(self.m_format);
    }
private:
    ffmpeg::av_format m_format;
    ffmpeg::av_stream m_stream{nullptr};
};

} // namespace vio::ffmpeg