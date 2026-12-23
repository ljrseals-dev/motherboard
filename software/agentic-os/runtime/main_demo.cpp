/**
 * Host-side demo: spawn orchestrator + compile agents under the runtime.
 */
#include "jowiphon/runtime.hpp"
#include "jowiphon/llvm_service.hpp"
#include <iostream>

namespace jowiphon::agents {
Agent::Entry make_compile_agent(LlvmService& svc, std::string module, std::string source);
Agent::Entry make_orchestrator(std::string goal);
}

int main() {
    using namespace jowiphon;

    Runtime rt;
    LlvmService llvm;

    auto orch = rt.spawn("orchestrator", 64 * 1024,
                         agents::make_orchestrator("build agentic-os demo"));
    if (!orch) {
        std::cerr << "spawn orchestrator failed\n";
        return 1;
    }

    auto comp = rt.spawn("compile", 128 * 1024,
                         agents::make_compile_agent(llvm, "demo_mod",
                             "define i32 @main() { ret i32 0 }"));
    if (!comp) {
        std::cerr << "spawn compile failed\n";
        return 1;
    }

    auto r = rt.run_until_idle();
    if (!r) {
        std::cerr << "run failed, error=" << static_cast<int>(r.error()) << '\n';
        return 1;
    }

    std::cout << "agents=" << rt.agent_count()
              << " llvm_cache=" << llvm.cache_size() << '\n';
    std::cout << "demo complete (façade mode — no real LLVM linkage required)\n";
    return 0;
}
