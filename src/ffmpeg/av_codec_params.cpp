#include <vio/ffmpeg/av_codec_params.hpp>

namespace vio::ffmpeg {

av_codec_params::av_codec_params(AVCodecParameters* params) noexcept
    : m_params(params)
{}

av_codec_params::operator AVCodecParameters*() noexcept {
    return m_params;
}

av_codec_params::operator const AVCodecParameters*() const noexcept {
    return m_params;
}

} // namespace vio::ffmpeg {