cmake_minimum_required(VERSION 3.20)

project(vio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(VIO_BUILD_APP "Build the sample app" ON)


find_package(ffmpeg-custom REQUIRED)
find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)

add_library(vio)

target_sources(vio
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/vio.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_codec_info.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_codec_params.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_codec.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_format.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_frame.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_packet.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ffmpeg/av_stream.cpp
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/vio/vio.hpp>
)

target_include_directories(vio
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(vio PUBLIC cxx_std_20)

# Link ffmpeg-custom libraries to vio
target_link_libraries(vio
  PUBLIC
    ffmpeg-custom::avcodec
    ffmpeg-custom::avformat
    ffmpeg-custom::avutil
    ffmpeg-custom::swscale
    fmt::fmt
    spdlog::spdlog
)

if(VIO_BUILD_APP)
  add_executable(vio_test_app ${CMAKE_CURRENT_SOURCE_DIR}/apps/vio_test/main.cpp)
  target_link_libraries(vio_test_app
    PRIVATE
      vio
      spdlog::spdlog
  )
endif()


