#include "jowiphon/hal.hpp"
#include <cassert>
#include <iostream>

int main() {
    jowiphon::hal::HostPlatform p;
    auto d = p.enumerate();
    assert(d && d->size() >= 4);
    auto mem = p.memory_bytes();
    assert(mem && *mem > 0);
    std::cout << "test_hal OK devices=" << d->size() << '\n';
    return 0;
}
