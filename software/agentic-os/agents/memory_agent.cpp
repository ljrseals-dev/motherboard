#include "jowiphon/agent.hpp"
#include "jowiphon/hierarchical_memory.hpp"
#include <iostream>

namespace jowiphon::agents {

Agent::Entry make_memory_agent(HierarchicalMemory& mem, std::string key, std::string value) {
    return [&mem, key = std::move(key), value = std::move(value)](Agent& self) -> Result<void> {
        MemoryRecord r;
        r.id = "rec-" + key;
        r.key = key;
        r.value = value;
        r.tier = MemoryTier::Hot;
        r.truth = TruthStatus::Plausible;
        r.provenance = std::string(self.name());
        auto st = mem.store(r);
        if (!st) return st;
        auto found = mem.search(key);
        if (!found) return std::unexpected(found.error());
        std::cout << "[memory_agent] stored key=" << key << " hits=" << found->size() << '\n';
        return {};
    };
}

}  // namespace jowiphon::agents
