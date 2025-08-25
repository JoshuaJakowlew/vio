#include "vio/vio.hpp"
#include <iostream>
#include <string>
#include <fstream>

#include <spdlog/spdlog.h>

#include "vio/input_format.hpp"
#include "vio/output_format.hpp"

// demux mp4 -> decode h264 -> encode libx264 -> save raw h264 stream
void process(const std::string& input_path);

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
        process(video_path);
    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
        return 1;
    }
    
    return 0;
}

void decode_frame(vio::ffmpeg::av_codec& decoder, const vio::ffmpeg::av_packet& packet, vio::ffmpeg::av_frame& frame, auto&& callback) {
    decoder.push(packet);
    while (!decoder.receive(frame)) {
        callback(frame);
        frame.unref();
    }
}
void encode_frame(vio::ffmpeg::av_codec& encoder, const vio::ffmpeg::av_frame& frame, vio::ffmpeg::av_packet& packet, auto&& callback) {
    encoder.push(frame);

    while (!encoder.receive(packet)) {
        callback(packet);
        packet.unref();
    }
}

void process(const std::string& input_path) {
    SPDLOG_INFO("Decoding video file: {}", input_path);

    auto input = vio::input_format::from_url(input_path);
    input.open();
    auto const & stream = input.stream();

    SPDLOG_INFO("Opened video file: {}", input_path);

    auto decoder_codec = vio::ffmpeg::av_codec_info::find_decoder("h264").value();
    auto decoder = vio::ffmpeg::av_codec::alloc(decoder_codec).value();
    decoder.set_params(stream->codecpar);
    decoder.open(decoder_codec);
    SPDLOG_INFO("Opened decoder");

    auto encoder_codec = vio::ffmpeg::av_codec_info::find_encoder("libx264").value();
    auto encoder = vio::ffmpeg::av_codec::alloc(encoder_codec).value();
    encoder.set_params(stream->codecpar);
    
    AVCodecContext* encoder_ptr = encoder;
    int fps = 10;
    encoder_ptr->time_base = (AVRational){1, fps};
    encoder_ptr->framerate = (AVRational){fps, 1};
    encoder_ptr->max_b_frames = 0;
    encoder_ptr->bit_rate = 15'000'000;
    // encoder_ptr->gop_size = 10;
    encoder_ptr->flags |= AV_CODEC_FLAG_GLOBAL_HEADER; // needed for h264

    encoder.open(encoder_codec);
    SPDLOG_INFO("Opened encoder");

    std::string output_path = fmt::format("./output.mp4", input_path);
    auto output = vio::output_format::name("mp4");
    if (!output.open(output_path, encoder.parameters().value())) {
        SPDLOG_ERROR("failed to open output: {}", output_path);
    }

    auto frame = vio::ffmpeg::av_frame::alloc().value();
    auto output_packet = vio::ffmpeg::av_packet::alloc().value();
    
    int frame_n = 0;

    while (auto pkt_view = input.read()) {
        auto & input_packet = pkt_view.value();
        decode_frame(
            decoder,
            input_packet,
            frame,
            [&](vio::ffmpeg::av_frame& frame) {
                // SPDLOG_INFO("decoded frame: pts={}", frame->pts);
                frame->pict_type = AV_PICTURE_TYPE_NONE;
                frame->pts = frame_n++;
                encode_frame(
                    encoder,
                    frame,
                    output_packet,
                    [&](vio::ffmpeg::av_packet& packet) {
                    // SPDLOG_INFO("encoded packet: pts={} dts={}", packet->pts, packet->dts);

                    auto etb = encoder->time_base;
                    auto stb = output.stream()->time_base;
                    // SPDLOG_INFO("enc tb: {}/{} st tb: {}/{}", etb.num, etb.den, stb.num, stb.den);
                    packet.rescale_ts(etb, stb);

                    output.write(packet);
                });
            }
        );
    }

    decode_frame(decoder, vio::ffmpeg::av_packet::eos(), frame, [](auto&&){});
    encode_frame(encoder, vio::ffmpeg::av_frame::eos(), output_packet, [](auto&&){});

    // SPDLOG_INFO("Write trailer");
    // out_format.write_trailer();

    // SPDLOG_INFO("Close output");
    // out_format.close_output();

    SPDLOG_INFO("Done");
}
