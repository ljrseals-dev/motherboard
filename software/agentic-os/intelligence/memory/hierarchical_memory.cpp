#include "jowiphon/hierarchical_memory.hpp"
#include <algorithm>
#include <cctype>

namespace jowiphon {

static std::int64_t now_unix() {
    using namespace std::chrono;
    return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}

Result<void> HierarchicalMemory::store(MemoryRecord rec) {
    if (rec.id.empty() || rec.key.empty()) return std::unexpected(Error::Invalid);
    std::lock_guard lock(mu_);
    if (rec.created_unix == 0) rec.created_unix = now_unix();
    rec.last_access_unix = now_unix();
    by_id_[rec.id] = std::move(rec);
    return {};
}

Result<MemoryRecord> HierarchicalMemory::get(StringView id) const {
    std::lock_guard lock(mu_);
    auto it = by_id_.find(std::string(id));
    if (it == by_id_.end()) return std::unexpected(Error::NotFound);
    auto copy = it->second;
    // const_cast for access time in real systems would use mutable field; keep simple
    return copy;
}

Result<std::vector<MemoryRecord>> HierarchicalMemory::search(StringView query, MemoryTier min_tier) const {
    std::string q(query);
    std::transform(q.begin(), q.end(), q.begin(), [](unsigned char c) { return std::tolower(c); });
    std::vector<MemoryRecord> out;
    std::lock_guard lock(mu_);
    for (const auto& [_, rec] : by_id_) {
        if (static_cast<int>(rec.tier) > static_cast<int>(min_tier)) continue;
        std::string hay = rec.key + " " + rec.value;
        std::transform(hay.begin(), hay.end(), hay.begin(), [](unsigned char c) { return std::tolower(c); });
        if (hay.find(q) != std::string::npos) out.push_back(rec);
    }
    return out;
}

Result<void> HierarchicalMemory::promote(StringView id, MemoryTier to) {
    std::lock_guard lock(mu_);
    auto it = by_id_.find(std::string(id));
    if (it == by_id_.end()) return std::unexpected(Error::NotFound);
    it->second.tier = to;
    it->second.last_access_unix = now_unix();
    return {};
}

std::size_t HierarchicalMemory::size() const {
    std::lock_guard lock(mu_);
    return by_id_.size();
}

}  // namespace jowiphon
