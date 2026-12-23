#include "jowiphon/arena.hpp"
#include <cstdlib>
#include <cstring>

namespace jowiphon {

Arena::Arena(std::size_t capacity_bytes) : capacity_(capacity_bytes) {
    if (capacity_bytes == 0) return;
    base_ = static_cast<std::byte*>(std::aligned_alloc(64, capacity_bytes));
    if (!base_) capacity_ = 0;
}

Arena::Arena(Arena&& o) noexcept
    : base_(o.base_), capacity_(o.capacity_), used_(o.used_) {
    o.base_ = nullptr;
    o.capacity_ = 0;
    o.used_ = 0;
}

Arena& Arena::operator=(Arena&& o) noexcept {
    if (this != &o) {
        if (base_) std::free(base_);
        base_ = o.base_;
        capacity_ = o.capacity_;
        used_ = o.used_;
        o.base_ = nullptr;
        o.capacity_ = 0;
        o.used_ = 0;
    }
    return *this;
}

Arena::~Arena() {
    if (base_) std::free(base_);
}

void* Arena::allocate(std::size_t size, std::size_t align) {
    if (!base_ || size == 0) return nullptr;
    std::size_t aligned = (used_ + (align - 1)) & ~(align - 1);
    if (aligned + size > capacity_) return nullptr;
    void* p = base_ + aligned;
    used_ = aligned + size;
    return p;
}

void Arena::reset() noexcept { used_ = 0; }

}  // namespace jowiphon
