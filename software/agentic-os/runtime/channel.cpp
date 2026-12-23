#include "jowiphon/channel.hpp"
#include "jowiphon/kernel_abi.h"

namespace jowiphon {

Channel::Channel(Cap send_cap, Cap recv_cap) : send_(send_cap), recv_(recv_cap) {}

Result<std::pair<Channel, Channel>> Channel::create_pair() {
    jow_cap_t a = 0, b = 0;
    jow_status_t st = jow_sys_channel_create(&a, &b);
    if (st != JOW_OK) return std::unexpected(static_cast<Error>(st));
    Channel left{a, kInvalidCap};
    Channel right{kInvalidCap, b};
    // In a real design each side would hold send+recv of opposite ends.
    // Simplified: one-way for the stub.
    return std::pair{std::move(left), std::move(right)};
}

Result<void> Channel::send(ConstByteSpan data) {
    if (send_ == kInvalidCap) return std::unexpected(Error::Invalid);
    jow_status_t st = jow_sys_channel_send(
        send_, data.data(), data.size_bytes());
    if (st != JOW_OK) return std::unexpected(static_cast<Error>(st));
    return {};
}

Result<std::size_t> Channel::recv(ByteSpan buffer) {
    if (recv_ == kInvalidCap) return std::unexpected(Error::Invalid);
    size_t n = 0;
    jow_status_t st = jow_sys_channel_recv(
        recv_, buffer.data(), buffer.size_bytes(), &n);
    if (st == JOW_ERR_AGAIN) return std::unexpected(Error::Again);
    if (st != JOW_OK) return std::unexpected(static_cast<Error>(st));
    return n;
}

}  // namespace jowiphon
