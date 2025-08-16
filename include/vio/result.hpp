#pragma once

#include <expected>
#include <string>

extern "C" {
#include <libavutil/error.h>
}

namespace vio {

template<typename T, typename E>
using result = std::expected<T, E>;

}