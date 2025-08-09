#include "vio/vio.hpp"
#include <iostream>
#include <stdexcept>

#include <expected>
#include <tuple>

#include <fmt/format.h>

#include "vio/result.hpp"

namespace vio {

std::string version() { return "0.1.0"; }

namespace {

auto open_input(const std::string& file_path) noexcept -> av_result<AVFormatContext*> {
    AVFormatContext * format_ctx{nullptr};
    if (const av_error err = avformat_open_input(&format_ctx, file_path.c_str(), nullptr, nullptr); err) {
        return std::unexpected(av_error{err});
    }

    if (const av_error err = avformat_find_stream_info(format_ctx, nullptr); err) {
        avformat_close_input(&format_ctx);
        return std::unexpected(av_error{err});
    }

    return format_ctx;
}

struct stream_codec_info {
    int stream;
    const AVCodec* codec;
};

auto find_codec(AVFormatContext* format_ctx) noexcept -> av_result<stream_codec_info> {
    const AVCodec* codec = nullptr;
    const int stream_id = av_find_best_stream(format_ctx, AVMediaType::AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
    if (stream_id < 0) {
        return std::unexpected(av_error{stream_id});
    }

    if (!codec) {
        return std::unexpected(av_error{AVERROR_DECODER_NOT_FOUND});
    }

    return stream_codec_info{stream_id, codec};
}

struct stream_codec_ctx_info {
    int stream_id;
    AVStream* stream;
    AVCodecContext* codec_ctx;
};

auto open_codec(AVFormatContext* format_ctx) noexcept -> av_result<stream_codec_ctx_info> {
    const auto stream_codec = find_codec(format_ctx);
    if (!stream_codec) {
        return std::unexpected(stream_codec.error());
    }
    auto [stream, codec] = stream_codec.value();

    AVCodecContext* codec_ctx = avcodec_alloc_context3(codec);
    if (!codec_ctx) {
        return std::unexpected(AVERROR(ENOMEM));
    }

    if (const av_error err = avcodec_parameters_to_context(codec_ctx, format_ctx->streams[stream]->codecpar); err) {
        avcodec_free_context(&codec_ctx);
        return std::unexpected(err);
    }

    if (const av_error err = avcodec_open2(codec_ctx, codec, nullptr); err) {
        avcodec_free_context(&codec_ctx);
        return std::unexpected(err);
    }

    return stream_codec_ctx_info{stream, format_ctx->streams[stream], codec_ctx};
}

void decode_packet(AVCodecContext* codec_ctx, AVPacket* packet, AVFrame* frame) {
    if (const av_error err = avcodec_send_packet(codec_ctx, packet); err) {
        throw std::runtime_error(fmt::format("Failed to send packet: {}", static_cast<std::string>(err)));
    }
    
    if (!packet) {
        std::cout << "Sent EOS packet" << std::endl;
        return;
    }
    // std::cout << "Sent packet" << std::endl;
    
    while (!av_error{avcodec_receive_frame(codec_ctx, frame)}) {
        // std::cout << "Received frame" << frame->width << "x" << frame->height << " " << frame->pts << std::endl;
    }
    av_frame_unref(frame);
}

} // namespace

void decode(const std::string& input_path) {
    auto format_ctx = open_input(input_path);
    if (!format_ctx) {
        throw std::runtime_error(fmt::format("Failed to open input file: {}", input_path));
    }

    auto stream_codec_ctx = open_codec(format_ctx.value());
    if (!stream_codec_ctx) {
        throw std::runtime_error(fmt::format("Failed to open codec: {}", input_path));
    }
    auto [stream_id, stream, codec_ctx] = stream_codec_ctx.value();
    std::cout << "Codec: " << codec_ctx->codec->name << " (" << codec_ctx->codec->long_name << ")" << std::endl;

    av_dump_format(format_ctx.value(), stream_id, input_path.c_str(), 0);

    AVPacket * packet = av_packet_alloc();
    if (!packet) {
        throw std::runtime_error("Failed to allocate packet");
    }

    AVFrame* frame = av_frame_alloc();
    if (!frame) {
        throw std::runtime_error("Failed to allocate frame");
    }

    while (!av_error{av_read_frame(format_ctx.value(), packet)}) {
        if (packet->stream_index == stream_id) {
            decode_packet(codec_ctx, packet, frame);
        }
        av_packet_unref(packet);
    }
    decode_packet(codec_ctx, nullptr, frame); // Send EOS packet

    av_packet_free(&packet);
    av_frame_free(&frame);

    avcodec_free_context(&codec_ctx);
    avformat_close_input(&format_ctx.value());

    std::cout << "Done" << std::endl;
}

} // namespace vio


