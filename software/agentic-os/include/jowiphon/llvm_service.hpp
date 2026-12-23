#pragma once
/**
 * LLVM compilation service façade (C++23).
 * Full LLVM linkage is optional; without it the service records requests only.
 */
#include "types.hpp"
#include <string>
#include <vector>

namespace jowiphon {

struct CompileRequest {
    std::string module_name;
    std::string source_or_ir;  // source text or bitcode-as-string for façade
    bool is_bitcode = false;
    std::vector<std::string> opt_passes;  // e.g. "mem2reg", "instcombine"
};

struct CompileResult {
    std::string object_image;  // opaque blob in façade mode
    std::string log;
};

class LlvmService {
public:
    LlvmService();
    ~LlvmService();

    /** Compile or record a request. Returns object image or error. */
    Result<CompileResult> compile(const CompileRequest& req);

    /** Cache lookup by module name. */
    Result<CompileResult> lookup(StringView module_name) const;

    [[nodiscard]] std::size_t cache_size() const noexcept;

private:
    struct Impl;
    Impl* impl_;
};

}  // namespace jowiphon
