#include "jowiphon/security.hpp"

namespace jowiphon {

void CapabilityGate::grant(Cap agent_cap, Privilege p) {
    table_[agent_cap] = static_cast<Privilege>(
        static_cast<unsigned>(table_[agent_cap]) | static_cast<unsigned>(p));
}

void CapabilityGate::revoke(Cap agent_cap) {
    table_.erase(agent_cap);
}

bool CapabilityGate::check(Cap agent_cap, Privilege need) const {
    auto it = table_.find(agent_cap);
    if (it == table_.end()) return false;
    return has(it->second, need) || has(it->second, Privilege::Admin);
}

}  // namespace jowiphon
