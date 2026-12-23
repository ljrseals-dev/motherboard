#include "jowiphon/hierarchical_memory.hpp"
#include <cassert>
#include <iostream>

int main() {
    jowiphon::HierarchicalMemory m;
    jowiphon::MemoryRecord r;
    r.id = "1"; r.key = "cpu"; r.value = "host-mock"; r.tier = jowiphon::MemoryTier::Hot;
    assert(m.store(r));
    auto g = m.get("1");
    assert(g && g->key == "cpu");
    auto s = m.search("cpu");
    assert(s && s->size() == 1);
    assert(m.promote("1", jowiphon::MemoryTier::Warm));
    std::cout << "test_memory OK\n";
    return 0;
}
