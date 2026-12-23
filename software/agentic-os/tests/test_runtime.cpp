#include "jowiphon/runtime.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace jowiphon;
    Runtime rt;
    int counter = 0;
    auto a = rt.spawn("t", 1024, [&](Agent&) -> Result<void> {
        ++counter;
        return {};
    });
    assert(a);
    assert(rt.run_until_idle());
    assert(counter == 1);
    std::cout << "test_runtime OK\n";
    return 0;
}
