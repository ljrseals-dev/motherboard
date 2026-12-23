#include "jowiphon/arena.hpp"
#include <cassert>
#include <iostream>

int main() {
    jowiphon::Arena a(4096);
    void* p1 = a.allocate(64);
    void* p2 = a.allocate(128, 32);
    assert(p1 && p2);
    assert(a.used() >= 64 + 128);
    a.reset();
    assert(a.used() == 0);
    std::cout << "test_arena OK\n";
    return 0;
}
