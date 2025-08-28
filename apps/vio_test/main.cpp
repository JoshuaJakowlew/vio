#include "vio/vio.hpp"
#include <string>

#include <spdlog/spdlog.h>

#include "vio/input_format.hpp"
#include "vio/output_format.hpp"
#include "vio/decoder.hpp"
#include "vio/encoder.hpp"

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

void process(const std::string& input_path) {
    SPDLOG_INFO("Decoding video file: {}", input_path);

    auto input = vio::input_format::from_url(input_path);
    input.open();
    auto const & stream = input.stream();

    SPDLOG_INFO("Opened video file: {}", input_path);

    auto decoder = vio::decoder::name("h264");
    decoder.open(stream);
    SPDLOG_INFO("Opened decoder");

    auto encoder = vio::encoder::name("libx264");
    encoder.open(stream);
    SPDLOG_INFO("Opened encoder");

    std::string output_path = fmt::format("./output.mp4", input_path);
    auto output = vio::output_format::name("mp4");
    if (!output.open(output_path, encoder.parameters())) {
        SPDLOG_ERROR("failed to open output: {}", output_path);
    }

    auto output_packet = vio::ffmpeg::av_packet::alloc().value();
    
    int frame_n = 0;

    while (auto pkt_view = input.read()) {
        auto & input_packet = pkt_view.value();

        decoder.decode_packet(input_packet);
        while (auto frame = decoder.receive_frame()) {
            frame->pict_type = AV_PICTURE_TYPE_NONE;
            frame->pts = frame_n++;

            encoder.encode_frame(frame.value());
            while (auto packet = encoder.receive_packet()) {
                auto etb = encoder.m_codec->time_base;
                auto stb = output.stream()->time_base;
                packet.value().rescale_ts(etb, stb);
                
                output.write(packet.value());
            }
        }
    }

    SPDLOG_INFO("Done");
}
