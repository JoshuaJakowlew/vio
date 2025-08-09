#pragma once

#include <expected>
#include <string>

extern "C" {
#include <libavutil/error.h>
}

namespace vio {

template<typename T, typename E>
using result = std::expected<T, E>;

struct av_error {
    int code;

    constexpr av_error(int code) noexcept
        : code(code)
    {}

    constexpr av_error(const av_error&) noexcept = default;
    constexpr av_error(av_error&&) noexcept = default;

    constexpr av_error& operator=(int code) noexcept {
        this->code = code; return *this;
    }

    constexpr av_error& operator=(const av_error&) noexcept = default;
    constexpr av_error& operator=(av_error&&) noexcept = default;

    [[nodiscard]] explicit operator std::string() const noexcept {
        return av_err2str(code);
    }

    [[nodiscard]] constexpr bool operator==(const av_error& rhs) const noexcept {
        return code == rhs.code;
    }

    [[nodiscard]] constexpr bool operator==(int rhs) const noexcept {
        return code == rhs;
    }

    // False if no error
    [[nodiscard]] operator bool() const noexcept {
        return code < 0;
    }
};

template<typename T>
using av_result = result<T, av_error>;

}