#include "jowiphon/agent.hpp"
#include <iostream>

namespace jowiphon::agents {

Agent::Entry make_diagnostic_agent() {
    return [](Agent& self) -> Result<void> {
        std::cout << "[diagnostic] agent=" << self.name()
                  << " arena_cap=" << self.arena().capacity()
                  << " arena_used=" << self.arena().used() << '\n';
        return {};
    };
}

}  // namespace jowiphon::agents
