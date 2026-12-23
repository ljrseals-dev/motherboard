/**
 * Multi-agent integration demonstration (JOS-07 / acceptance).
 */
#include "jowiphon/runtime.hpp"
#include "jowiphon/llvm_service.hpp"
#include "jowiphon/hierarchical_memory.hpp"
#include "jowiphon/hal.hpp"
#include "jowiphon/security.hpp"
#include <iostream>

namespace jowiphon::agents {
Agent::Entry make_compile_agent(LlvmService& svc, std::string module, std::string source);
Agent::Entry make_orchestrator(std::string goal);
Agent::Entry make_monitor_agent(hal::Platform& plat);
Agent::Entry make_memory_agent(HierarchicalMemory& mem, std::string key, std::string value);
Agent::Entry make_diagnostic_agent();
}

int main() {
    using namespace jowiphon;

    Runtime rt;
    LlvmService llvm;
    HierarchicalMemory memory;
    hal::HostPlatform platform;
    CapabilityGate gate;

    // Grant a synthetic admin cap for demo (real system would mint per-agent caps)
    Cap demo_cap = 1;
    gate.grant(demo_cap, Privilege::Admin);
    if (!gate.check(demo_cap, Privilege::SpawnAgent)) {
        std::cerr << "capability gate failed\n";
        return 1;
    }

    auto r1 = rt.spawn("orchestrator", 64*1024, agents::make_orchestrator("integration demo"));
    auto r2 = rt.spawn("compile", 128*1024, agents::make_compile_agent(llvm, "hello", "int main(){return 0;}"));
    auto r3 = rt.spawn("monitor", 64*1024, agents::make_monitor_agent(platform));
    auto r4 = rt.spawn("memory", 64*1024, agents::make_memory_agent(memory, "board", "Jowiphon MB-01 proposed"));
    auto r5 = rt.spawn("diagnostic", 32*1024, agents::make_diagnostic_agent());

    if (!r1 || !r2 || !r3 || !r4 || !r5) {
        std::cerr << "spawn failure\n";
        return 1;
    }

    auto run = rt.run_until_idle();
    if (!run) {
        std::cerr << "run error " << static_cast<int>(run.error()) << '\n';
        return 1;
    }

    std::cout << "=== integration summary ===\n";
    std::cout << "agents=" << rt.agent_count()
              << " llvm_cache=" << llvm.cache_size()
              << " memory_records=" << memory.size() << '\n';
    std::cout << "HAL=" << platform.name() << " (SIMULATED)\n";
    std::cout << "STATUS: multi-agent orchestration TESTED on host\n";
    return 0;
}
