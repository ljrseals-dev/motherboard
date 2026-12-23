#pragma once
/**
 * Typed message channel façade over kernel IPC (C++23).
 */
#include "types.hpp"
#include <vector>

namespace jowiphon {

class Channel {
public:
    Channel() = default;
    explicit Channel(Cap send_cap, Cap recv_cap);

    static Result<std::pair<Channel, Channel>> create_pair();

    Result<void> send(ConstByteSpan data);
    Result<std::size_t> recv(ByteSpan buffer);

    [[nodiscard]] Cap send_cap() const noexcept { return send_; }
    [[nodiscard]] Cap recv_cap() const noexcept { return recv_; }
    [[nodiscard]] bool valid() const noexcept { return send_ != kInvalidCap || recv_ != kInvalidCap; }

private:
    Cap send_ = kInvalidCap;
    Cap recv_ = kInvalidCap;
};

}  // namespace jowiphon
