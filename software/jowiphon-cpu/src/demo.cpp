#include "jowcpu/cpu.hpp"
#include <iostream>

// Minimal: x1=5, x2=7, x3=x1+x2, EBREAK  (branch-free)
static const uint32_t prog[] = {
  0x00500093,  // ADDI x1, x0, 5
  0x00700113,  // ADDI x2, x0, 7
  0x002081B3,  // ADD  x3, x1, x2
  0x00100073,  // EBREAK
};

int main() {
  using namespace jowcpu;

  // 1) CPU integer program
  Cpu cpu;
  cpu.reset();
  cpu.load_program(prog, 4);
  cpu.run(32);
  std::cout << "CPU prog: x3=" << cpu.reg(3)
            << " halted=" << cpu.halted
            << " cycles=" << cpu.cycles << "\n";

  // 2) Math core CORDIC 90° driven from host (same peripheral the CPU MMIO uses)
  MathCore math;
  math.reset();
  math.issue((8u << 16) | 0x4000);
  for (int i = 0; i < 20; ++i) math.tick();
  std::cout << "CORDIC 90deg: sin_q14=" << int16_t(math.result_hi())
            << " cos_q14=" << int16_t(math.result_lo())
            << " valid=" << math.valid() << "\n";

  // 3) ALU via math core: 100+23
  math.reset();
  math.issue((1u << 16) | 100);
  math.issue((2u << 16) | 0);
  math.issue((3u << 16) | 23);
  math.issue((4u << 16) | 0);
  math.issue((5u << 16) | 0);  // ADD
  for (int i = 0; i < 4; ++i) math.tick();
  uint32_t sum = math.result_lo() | (uint32_t(math.result_hi()) << 16);
  std::cout << "ALU ADD 100+23=" << sum << "\n";

  std::cout << "Jowiphon CPU demo complete (host simulation)\n";
  std::cout << "Sources: sky130-math-core interface + Neuro-Silica step/fault style\n";
  return 0;
}
