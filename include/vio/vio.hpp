#pragma once

#include <string>
#include <memory>

// FFmpeg headers
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}



namespace vio {

void decode(const std::string& input_path);

std::string version();
bool reencode_video_file(const std::string& input_path, const std::string& output_path);

// Video info structure
struct VideoInfo {
    int width = 0;
    int height = 0;
    int fps_num = 0;
    int fps_den = 0;
    int duration_seconds = 0;
    std::string codec_name;
};

// Get video information
VideoInfo get_video_info(const std::string& file_path);

}  // namespace vio


