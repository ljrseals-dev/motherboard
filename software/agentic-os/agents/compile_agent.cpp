/**
 * System agent: drives the LLVM service for a compile request.
 */
#include "jowiphon/agent.hpp"
#include "jowiphon/llvm_service.hpp"
#include "jowiphon/runtime.hpp"
#include <iostream>

namespace jowiphon {
namespace agents {

Agent::Entry make_compile_agent(LlvmService& svc, std::string module, std::string source) {
    return [&svc, module = std::move(module), source = std::move(source)](Agent& self) -> Result<void> {
        (void)self;
        CompileRequest req;
        req.module_name = module;
        req.source_or_ir = source;
        req.opt_passes = {"mem2reg", "instcombine", "simplifycfg"};
        auto r = svc.compile(req);
        if (!r) return std::unexpected(r.error());
        std::cout << "[compile_agent] " << r->log << " image=" << r->object_image << '\n';
        return {};
    };
}

}  // namespace agents
}  // namespace jowiphon
