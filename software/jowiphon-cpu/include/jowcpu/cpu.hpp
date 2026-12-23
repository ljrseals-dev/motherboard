#pragma once
/**
 * Unpipelined RV32I-lite teaching core (host simulation).
 * Memory map aligned with sky130-math-core math_soc prototype description.
 * Fault / step model inspired by ljrseals-dev/CPU (Neuro-Silica) research style.
 */
#include "memory.hpp"
#include "types.hpp"
#include <array>
#include <cstdint>

namespace jowcpu {

class Cpu {
public:
  Memory mem;
  std::array<uint32_t, 32> x{};
  uint32_t pc = 0;
  uint64_t cycles = 0;
  Fault fault = Fault::None;
  bool halted = false;

  void reset();
  void load_program(const uint32_t* words, std::size_t n);
  /** Execute one instruction; returns false if halted or faulted. */
  bool step();
  /** Run up to max_steps or until halt/fault. */
  void run(int max_steps);

  [[nodiscard]] uint32_t reg(unsigned i) const { return i ? x[i & 31] : 0; }

private:
  void set_reg(unsigned i, uint32_t v) { if (i) x[i & 31] = v; }
  bool exec(uint32_t inst);
};

}  // namespace jowcpu
