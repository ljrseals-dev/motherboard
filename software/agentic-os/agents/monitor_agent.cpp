#include "jowiphon/agent.hpp"
#include "jowiphon/hal.hpp"
#include <iostream>

namespace jowiphon::agents {

Agent::Entry make_monitor_agent(hal::Platform& plat) {
    return [&plat](Agent& self) -> Result<void> {
        auto devs = plat.enumerate();
        if (!devs) return std::unexpected(devs.error());
        std::cout << "[monitor] platform=" << plat.name() << " devices=" << devs->size() << '\n';
        for (const auto& d : *devs) {
            std::cout << "  - " << d.id << " present=" << (d.present ? "yes" : "no")
                      << " (" << d.description << ")\n";
        }
        auto mem = plat.memory_bytes();
        if (mem) std::cout << "[monitor] memory_bytes=" << *mem << '\n';
        (void)self;
        return {};
    };
}

}  // namespace jowiphon::agents
