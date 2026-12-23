#pragma once
/**
 * Deterministic arena allocator for agent lifetimes (C++23).
 */
#include "types.hpp"
#include <cstddef>
#include <new>
#include <vector>

namespace jowiphon {

class Arena {
public:
    explicit Arena(std::size_t capacity_bytes);
    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;
    Arena(Arena&&) noexcept;
    Arena& operator=(Arena&&) noexcept;
    ~Arena();

    [[nodiscard]] void* allocate(std::size_t size, std::size_t align = alignof(std::max_align_t));
    void reset() noexcept;

    template <typename T, typename... Args>
    T* create(Args&&... args) {
        void* p = allocate(sizeof(T), alignof(T));
        if (!p) return nullptr;
        return new (p) T(static_cast<Args&&>(args)...);
    }

    [[nodiscard]] std::size_t used() const noexcept { return used_; }
    [[nodiscard]] std::size_t capacity() const noexcept { return capacity_; }

private:
    std::byte* base_ = nullptr;
    std::size_t capacity_ = 0;
    std::size_t used_ = 0;
};

}  // namespace jowiphon
