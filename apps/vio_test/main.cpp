#include "vio/vio.hpp"
#include <iostream>
#include <string>
#include <fstream>

#include <spdlog/spdlog.h>

void decode(const std::string& input_path);

int main(int argc, char* argv[]) {
    spdlog::set_level(spdlog::level::debug);
    spdlog::set_pattern("[%H:%M:%S] [%t] [%s:%#] [%^%L%$] %v");

    SPDLOG_INFO("VIO Library Version: {}", vio::version());
    
    if (argc < 2) {
        SPDLOG_INFO("Usage: {} <video_file_path>", argv[0]);
        SPDLOG_INFO("Example: {} sample.mp4", argv[0]);
        return 1;
    }
    
    std::string video_path = argv[1];
    
    try {
        // av_log_set_level(AV_LOG_QUIET);
        decode(video_path);
    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
        return 1;
    }
    
    return 0;
}

void decode_frame(vio::ffmpeg::av_codec& decoder, const vio::ffmpeg::av_packet& packet, vio::ffmpeg::av_frame& frame, auto&& callback) {
    decoder.push_packet(packet);
    while (!decoder.receive_frame(frame)) {
        callback(frame);
        frame.unref();
    }
}
void encode_frame(vio::ffmpeg::av_codec& encoder, const vio::ffmpeg::av_frame& frame, vio::ffmpeg::av_packet& packet, auto&& callback) {
    encoder.push_frame(frame);

    while (!encoder.receive_packet(packet)) {
        callback(packet);
        packet.unref();
    }
}

void decode(const std::string& input_path) {
    SPDLOG_INFO("Decoding video file: {}", input_path);

    auto format = vio::ffmpeg::av_format::open_url(input_path).value();
    SPDLOG_INFO("Opened video file: {}", input_path);

    SPDLOG_INFO("Finding stream info");
    format.find_stream_info();
    auto stream = format.video_streams().front();
    SPDLOG_INFO("Found video stream");

    auto decoder_codec = vio::ffmpeg::av_codec_info::find_decoder("h264").value();
    auto decoder = vio::ffmpeg::av_codec::alloc(decoder_codec).value();
    decoder.set_params(static_cast<AVStream*>(stream)->codecpar);
    decoder.open(decoder_codec);
    SPDLOG_INFO("Opened decoder");

    auto encoder_codec = vio::ffmpeg::av_codec_info::find_encoder("libx264").value();
    auto encoder = vio::ffmpeg::av_codec::alloc(encoder_codec).value();
    encoder.set_params(static_cast<AVStream*>(stream)->codecpar);
    
    AVCodecContext* encoder_ptr = encoder;
    encoder_ptr->time_base = (AVRational){1, 5};
    encoder_ptr->framerate = (AVRational){5, 1};
    encoder_ptr->max_b_frames = 0;
    encoder_ptr->bit_rate = 1000;
    encoder_ptr->gop_size = 10;
    
    encoder.open(encoder_codec);
    SPDLOG_INFO("Opened encoder");

    std::ofstream output(fmt::format("{}-enc.h264", input_path), std::ios_base::binary);

    auto input_packet = vio::ffmpeg::av_packet::alloc().value();
    auto frame = vio::ffmpeg::av_frame::alloc().value();
    auto output_packet = vio::ffmpeg::av_packet::alloc().value();
    
    while (!format.read_frame(input_packet)) {
        if (static_cast<AVPacket*>(input_packet)->stream_index == static_cast<AVStream*>(stream)->index) {
            decode_frame(
                decoder,
                input_packet,
                frame,
                [&](const vio::ffmpeg::av_frame& frame) {
                    SPDLOG_INFO("decoded frame");
                    encode_frame(
                        encoder,
                        frame,
                        output_packet,
                        [&](const vio::ffmpeg::av_packet& packet) {
                        SPDLOG_INFO("encoded packet");
                        const AVPacket *pkt = packet;
                        output.write(reinterpret_cast<char*>(pkt->buf->data), pkt->buf->size);
                    });
                }
            );
        }
        input_packet.unref();
    }
    // decode_frame(decoder, vio::ffmpeg::av_packet::eos(), frame);
}

void encode(const vio::ffmpeg::av_frame& frame) {
    auto codec = vio::ffmpeg::av_codec_info::find_encoder("libx264").value();
    auto encoder = vio::ffmpeg::av_codec::alloc(codec).value();
    
    const AVFrame* frame_ptr = frame;
    AVCodecContext* encoder_ptr = encoder;
    
    /* put sample parameters */
    encoder_ptr->bit_rate = 400000;
    /* resolution must be a multiple of two */
    encoder_ptr->width = frame_ptr->width;
    encoder_ptr->height = frame_ptr->height;
    /* frames per second */
    encoder_ptr->time_base = (AVRational){1, 25};
    encoder_ptr->framerate = (AVRational){25, 1};

    /* emit one intra frame every ten frames
     * check frame pict_type before passing frame
     * to encoder, if frame->pict_type is AV_PICTURE_TYPE_I
     * then gop_size is ignored and the output of encoder
     * will always be I frame irrespective to gop_size
     */
    encoder_ptr->gop_size = 10;
    encoder_ptr->max_b_frames = 1;
    encoder_ptr->pix_fmt = AV_PIX_FMT_YUV420P;

    encoder.open(codec);

    auto out_packet = vio::ffmpeg::av_packet::alloc().value();
    encoder.push_frame(frame);

    while (!encoder.receive_packet(out_packet)) {
        // do something with the packet
        SPDLOG_INFO("got packet");
        out_packet.unref();
    }
}



