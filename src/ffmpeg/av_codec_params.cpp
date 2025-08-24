#include <vio/ffmpeg/av_codec_params.hpp>

namespace vio::ffmpeg {

av_codec_params::av_codec_params(AVCodecParameters* params) noexcept
    : wrapped_pointer(params)
{}

} // namespace vio::ffmpeg {