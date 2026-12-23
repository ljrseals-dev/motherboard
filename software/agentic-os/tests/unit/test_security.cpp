#include "jowiphon/security.hpp"
#include <cassert>
#include <iostream>

int main() {
    jowiphon::CapabilityGate g;
    jowiphon::Cap c = 42;
    assert(!g.check(c, jowiphon::Privilege::Compile));
    g.grant(c, jowiphon::Privilege::Compile | jowiphon::Privilege::MemoryRead);
    assert(g.check(c, jowiphon::Privilege::Compile));
    assert(!g.check(c, jowiphon::Privilege::Admin));
    g.grant(c, jowiphon::Privilege::Admin);
    assert(g.check(c, jowiphon::Privilege::SpawnAgent));
    std::cout << "test_security OK\n";
    return 0;
}
