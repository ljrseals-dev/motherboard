/**
 * Orchestrator agent — decomposes a high-level goal into sub-work (skeleton).
 */
#include "jowiphon/agent.hpp"
#include <iostream>

namespace jowiphon {
namespace agents {

Agent::Entry make_orchestrator(std::string goal) {
    return [goal = std::move(goal)](Agent& self) -> Result<void> {
        std::cout << "[orchestrator] goal: " << goal << '\n';
        std::cout << "[orchestrator] agent=" << self.name()
                  << " arena_used=" << self.arena().used() << '\n';
        // Real system would spawn child agents via Runtime handle.
        return {};
    };
}

}  // namespace agents
}  // namespace jowiphon
