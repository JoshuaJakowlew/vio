from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout

class VioRecipe(ConanFile):
    """Consumer recipe that generates CMake files and declares requirements.

    This converts the previous conanfile.txt to the Conan 2 Python API.
    """

    # No name/version: this is a consumer recipe for building the app/library in this repo
    settings = "os", "arch", "compiler", "build_type"

    def requirements(self):
        self.requires("spdlog/1.15.3")
        self.requires("fmt/11.2.0")
        self.requires(
            "ffmpeg-custom/7.1.1",
            options={
                # Core components
                "shared": False,
                "fPIC": True,
                "avdevice": False,
                "avcodec": True,
                "avformat": True,
                "swresample": False,
                "swscale": True,
                "postproc": False,
                "avfilter": False,

                # Limit codecs/libs to H.264 only
                "with_libx264": True,    # SW H.264 encoder
                "with_openh264": False,
                "with_libx265": False,
                "with_libvpx": False,
                "with_libmp3lame": False,
                "with_libfdk_aac": False,
                "with_libwebp": False,
                "with_openjpeg": False,
                "with_libsvtav1": False,
                "with_libaom": False,
                "with_libdav1d": False,
                "with_opus": False,
                "with_vorbis": False,

                # Compression/utility
                "with_zlib": True,
                "with_bzip2": False,
                "with_lzma": False,
                "with_libiconv": False,

                # UI/Fonts/Graphics (disable X11 deps)
                "with_freetype": False,
                "with_libxml2": False,
                "with_fontconfig": False,
                "with_fribidi": False,
                "with_sdl": False,
                "with_xcb": False,
                "with_xlib": False,

                # Hardware acceleration (Linux)
                "with_vaapi": True,
                "with_vdpau": False,
                "with_vulkan": False,
                "with_libdrm": True,

                # System audio IO we don't need
                "with_libalsa": False,
                "with_pulse": False,
                "with_soxr": False,

                # Networking/SSL not needed
                "with_zeromq": False,
                "with_ssl": False,

                # No CLI tools
                "with_programs": False,

                # Restrict enabled components explicitly
                "disable_everything": True,
                "enable_encoders": "libx264,h264_vaapi",
                "enable_decoders": "h264",
                "enable_muxers": "mp4",
                "enable_demuxers": "mov",
                # Enable local file protocols to open paths via avformat_open_input
                "enable_protocols": "file,pipe",
                # Parsers can be required by some containers/codecs (safe to enable h264)
                "enable_parsers": "h264",
            }
        )

    def layout(self):
        cmake_layout(self)

    def generate(self):
        toolchain = CMakeToolchain(self)
        toolchain.generate()

        deps = CMakeDeps(self)
        deps.generate()

    def configure(self):
        # Ensure libva is headless: no X11/Wayland, only DRM for VAAPI
        try:
            self.options["libva"].with_x11 = False
            self.options["libva"].with_wayland = False
            self.options["libva"].with_drm = True
        except Exception:
            pass

