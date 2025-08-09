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
        vio::decode(video_path);
    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
        return 1;
    }
    
    return 0;
}


