#pragma once
/**
 * Capability gate for agents (C++23).
 * Agents must hold a capability token to access runtime/kernel operations.
 */
#include "types.hpp"
#include <unordered_map>

namespace jowiphon {

enum class Privilege : unsigned {
    None        = 0,
    SpawnAgent  = 1 << 0,
    Compile     = 1 << 1,
    MemoryWrite = 1 << 2,
    MemoryRead  = 1 << 3,
    HalEnumerate= 1 << 4,
    Admin       = 1u << 31
};

inline Privilege operator|(Privilege a, Privilege b) {
    return static_cast<Privilege>(static_cast<unsigned>(a) | static_cast<unsigned>(b));
}
inline bool has(Privilege set, Privilege bit) {
    return (static_cast<unsigned>(set) & static_cast<unsigned>(bit)) != 0;
}

class CapabilityGate {
public:
    void grant(Cap agent_cap, Privilege p);
    void revoke(Cap agent_cap);
    [[nodiscard]] bool check(Cap agent_cap, Privilege need) const;

private:
    std::unordered_map<Cap, Privilege> table_;
};

}  // namespace jowiphon
