#pragma once

#include <type_traits>
#include <concepts>

namespace vio::ffmpeg {
    template <typename Ptr>
    class wrapped_pointer {
    public:
        wrapped_pointer(Ptr * ptr) noexcept
            : m_ptr(ptr)
        {}

        [[nodiscard]] constexpr operator Ptr*() noexcept
            requires (!std::is_const_v<Ptr>)
        { return m_ptr; }
        
        [[nodiscard]] constexpr operator const Ptr*() const noexcept
        { return m_ptr; }

        [[nodiscard]] constexpr Ptr* operator->() noexcept
            requires (!std::is_const_v<Ptr>)
        { return m_ptr; }
        
        [[nodiscard]] constexpr const Ptr* operator->() const noexcept
        { return m_ptr; }
    protected:
        Ptr *m_ptr = nullptr;
    };

    static_assert(std::is_nothrow_move_constructible_v<wrapped_pointer<int>>);
    static_assert(std::is_nothrow_move_constructible_v<wrapped_pointer<const int>>);
    static_assert(std::is_nothrow_move_assignable_v<wrapped_pointer<int>>);
    static_assert(std::is_nothrow_move_assignable_v<wrapped_pointer<const int>>);

    static_assert(std::is_nothrow_copy_constructible_v<wrapped_pointer<int>>);
    static_assert(std::is_nothrow_copy_constructible_v<wrapped_pointer<const int>>);
    static_assert(std::is_nothrow_copy_assignable_v<wrapped_pointer<int>>);
    static_assert(std::is_nothrow_copy_assignable_v<wrapped_pointer<const int>>);
} // namespace vio::ffmpeg