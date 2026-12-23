#include "jowcpu/math_core.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
  jowcpu::MathCore m;
  m.reset();
  // Load A=10, B=3, ADD
  m.issue((1u << 16) | 10);
  m.issue((3u << 16) | 3);
  m.issue((5u << 16) | 0);  // ALU ADD
  for (int i = 0; i < 4; ++i) m.tick();
  assert(m.valid());
  uint32_t r = m.result_lo() | (uint32_t(m.result_hi()) << 16);
  assert(r == 13);

  m.reset();
  // CORDIC 90°: din=0x4000 → sin≈1, cos≈0 in Q14
  m.issue((8u << 16) | 0x4000);
  for (int i = 0; i < 20; ++i) m.tick();
  assert(m.valid());
  int16_t s = int16_t(m.result_hi());
  int16_t c = int16_t(m.result_lo());
  assert(std::abs(s - 16384) < 2);
  assert(std::abs(int(c)) < 2);
  std::cout << "test_alu_math OK sin=" << s << " cos=" << c << "\n";
  return 0;
}
