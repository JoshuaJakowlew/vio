#include "vio/vio.hpp"
#include <iostream>
#include <stdexcept>

namespace vio {

std::string version() { return "0.1.0"; }

VideoInfo get_video_info(const std::string& file_path) {
    VideoInfo info;
    
    // Open input file
    AVFormatContext* format_ctx = nullptr;
    
    if (auto err = avformat_open_input(&format_ctx, file_path.c_str(), nullptr, nullptr); err != 0) {
        throw std::runtime_error("Could not open input file: " + file_path + " " + av_err2str(err));
    }
    
    // Find stream info
    if (avformat_find_stream_info(format_ctx, nullptr) < 0) {
        avformat_close_input(&format_ctx);
        throw std::runtime_error("Could not find stream information");
    }
    
    // Find video stream
    int video_stream_idx = -1;
    for (unsigned int i = 0; i < format_ctx->nb_streams; i++) {
        if (format_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            video_stream_idx = i;
            break;
        }
    }
    
    if (video_stream_idx == -1) {
        avformat_close_input(&format_ctx);
        throw std::runtime_error("Could not find video stream");
    }
    
    AVStream* video_stream = format_ctx->streams[video_stream_idx];
    AVCodecParameters* codec_params = video_stream->codecpar;
    
    // Get video information
    info.width = codec_params->width;
    info.height = codec_params->height;
    info.fps_num = video_stream->r_frame_rate.num;
    info.fps_den = video_stream->r_frame_rate.den;
    info.duration_seconds = static_cast<int>(video_stream->duration * av_q2d(video_stream->time_base));
    
    // // Get codec name
    const AVCodec* codec = avcodec_find_decoder(codec_params->codec_id);
    if (codec) {
        info.codec_name = codec->name;
    }
    
    avformat_close_input(&format_ctx);
    return info;
}

}  // namespace vio


