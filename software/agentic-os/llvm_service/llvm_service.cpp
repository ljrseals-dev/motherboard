#include "jowiphon/llvm_service.hpp"
#include <unordered_map>

namespace jowiphon {

struct LlvmService::Impl {
    std::unordered_map<std::string, CompileResult> cache;
};

LlvmService::LlvmService() : impl_(new Impl) {}
LlvmService::~LlvmService() { delete impl_; }

Result<CompileResult> LlvmService::compile(const CompileRequest& req) {
    if (req.module_name.empty()) return std::unexpected(Error::Invalid);

    CompileResult out;
    out.log = "façade: recorded compile for module '" + req.module_name + "'";
    if (!req.opt_passes.empty()) {
        out.log += " passes=";
        for (const auto& p : req.opt_passes) {
            out.log += p;
            out.log += ',';
        }
    }
    // Façade object image: just echo a tag; real build would emit ELF/Mach-O.
    out.object_image = "JOWIPHON_OBJECT:" + req.module_name;

    impl_->cache[req.module_name] = out;
    return out;
}

Result<CompileResult> LlvmService::lookup(StringView module_name) const {
    auto it = impl_->cache.find(std::string(module_name));
    if (it == impl_->cache.end()) return std::unexpected(Error::NotFound);
    return it->second;
}

std::size_t LlvmService::cache_size() const noexcept {
    return impl_->cache.size();
}

}  // namespace jowiphon
