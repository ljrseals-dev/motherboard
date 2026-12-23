#pragma once
/**
 * Hierarchical memory for agents (C++23).
 * Concepts adapted from DualBrain HierarchicalMemory hook and 5-Senses archive/provenance.
 * Classification: IMPLEMENTED (in-process); not a port of the Python 5-Senses codebase.
 */
#include "types.hpp"
#include <chrono>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace jowiphon {

enum class MemoryTier { Hot, Warm, Cold, Archived };

enum class TruthStatus {
    Official,
    Consensus,
    Plausible,
    Speculative,
    Unknown
};

struct MemoryRecord {
    std::string id;
    std::string key;
    std::string value;
    MemoryTier tier = MemoryTier::Hot;
    TruthStatus truth = TruthStatus::Unknown;
    std::string provenance;  // source system / agent
    std::int64_t created_unix = 0;
    std::int64_t last_access_unix = 0;
};

class HierarchicalMemory {
public:
    Result<void> store(MemoryRecord rec);
    Result<MemoryRecord> get(StringView id) const;
    Result<std::vector<MemoryRecord>> search(StringView query, MemoryTier min_tier = MemoryTier::Archived) const;
    Result<void> promote(StringView id, MemoryTier to);
    [[nodiscard]] std::size_t size() const;

private:
    mutable std::mutex mu_;
    std::map<std::string, MemoryRecord> by_id_;
};

}  // namespace jowiphon
