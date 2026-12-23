#include "jowcpu/cpu.hpp"
#include <cassert>
#include <iostream>

// Program: x1 = 5; x2 = 7; x3 = x1+x2; EBREAK
// ADDI x1,x0,5
// ADDI x2,x0,7
// ADD  x3,x1,x2
// EBREAK
static const uint32_t prog[] = {
  0x00500093,  // ADDI x1, x0, 5
  0x00700113,  // ADDI x2, x0, 7
  0x002081B3,  // ADD  x3, x1, x2
  0x00100073,  // EBREAK
};

int main() {
  jowcpu::Cpu cpu;
  cpu.reset();
  cpu.load_program(prog, 4);
  cpu.run(32);
  assert(cpu.halted);
  assert(cpu.reg(1) == 5);
  assert(cpu.reg(2) == 7);
  assert(cpu.reg(3) == 12);
  std::cout << "test_cpu_prog OK x3=" << cpu.reg(3) << " cycles=" << cpu.cycles << "\n";
  return 0;
}
