#pragma once
/**
 * Common types for the Jowiphon agent runtime (C++23).
 */
#include <cstdint>
#include <expected>
#include <span>
#include <string_view>

namespace jowiphon {

using Cap = std::uint64_t;
inline constexpr Cap kInvalidCap = 0;

enum class Error : int {
    Ok = 0,
    NoMemory = 1,
    Invalid = 2,
    Permission = 3,
    Again = 4,
    Io = 5,
    NotFound = 6,
    AlreadyExists = 7,
    Runtime = 8
};

template <typename T>
using Result = std::expected<T, Error>;

using ByteSpan = std::span<std::byte>;
using ConstByteSpan = std::span<const std::byte>;
using StringView = std::string_view;

}  // namespace jowiphon
