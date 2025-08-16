#include <vio/ffmpeg/av_codec.hpp>


namespace vio::ffmpeg {

av_result<av_codec> av_codec::alloc(av_codec_info codec_info) noexcept
{
    AVCodecContext* codec_ctx = avcodec_alloc_context3(codec_info);
    if (!codec_ctx) {
        return std::unexpected(AVERROR(ENOMEM));
    }

    return av_codec(codec_ctx);
}

av_codec::av_codec(AVCodecContext* codec_ctx) noexcept
    : m_codec_ctx(codec_ctx)
{}

av_codec::~av_codec() noexcept {
    avcodec_free_context(&m_codec_ctx);
}

av_codec::av_codec(av_codec&& other) noexcept
    : m_codec_ctx(other.m_codec_ctx)
{
    other.m_codec_ctx = nullptr;
}

av_codec& av_codec::operator=(av_codec&& other) noexcept {
    if (this != &other) {
        m_codec_ctx = other.m_codec_ctx;
        other.m_codec_ctx = nullptr;
    }
    return *this;
}

av_codec::operator AVCodecContext*() noexcept {
    return m_codec_ctx;
}

av_error av_codec::set_params(av_codec_params params) noexcept {
    return avcodec_parameters_to_context(m_codec_ctx, params);
}

av_error av_codec::open(av_codec_info codec_info) noexcept {
    return avcodec_open2(m_codec_ctx, codec_info, nullptr);
}

av_error av_codec::push(av_packet const & packet) noexcept {
    return avcodec_send_packet(m_codec_ctx, packet);
}

av_error av_codec::push(av_frame const & frame) noexcept {
    return avcodec_send_frame(m_codec_ctx, frame);
}

av_error av_codec::receive(av_packet& packet) noexcept {
    return avcodec_receive_packet(m_codec_ctx, packet);
}

av_error av_codec::receive(av_frame& frame) noexcept {
    return avcodec_receive_frame(m_codec_ctx, frame);
}

} // namespace vio::ffmpeg