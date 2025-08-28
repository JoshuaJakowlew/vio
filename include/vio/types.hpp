#pragma once

#include <type_traits>

namespace vio {

template <typename T, typename U>
using const_like = std::conditional_t<std::is_const_v<T>, std::add_const_t<U>, U>;

} // namespace vio