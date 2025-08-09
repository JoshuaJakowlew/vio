#include "vio/vio.hpp"
#include <iostream>
#include <string>

#include <spdlog/spdlog.h>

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
        // Get video information
        SPDLOG_INFO("=== Getting Video Information ===");
        vio::VideoInfo info = vio::get_video_info(video_path);
        
        SPDLOG_INFO("Video file: {}", video_path);
        SPDLOG_INFO("Resolution: {}x{}", info.width, info.height);
        SPDLOG_INFO("FPS: {}/{} ({})", info.fps_num, info.fps_den, static_cast<double>(info.fps_num) / info.fps_den);
        SPDLOG_INFO("Duration: {} seconds", info.duration_seconds);
        SPDLOG_INFO("Codec: {}", info.codec_name);        
    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
        return 1;
    }
    
    return 0;
}


