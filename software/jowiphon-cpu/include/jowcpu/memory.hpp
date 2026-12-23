#pragma once
#include "types.hpp"
#include "math_core.hpp"
#include <array>
#include <cstdint>

namespace jowcpu {

class Memory {
public:
  static constexpr uint32_t PROG_BASE = 0x0000;
  static constexpr uint32_t PROG_WORDS = 64;
  static constexpr uint32_t DATA_BASE = 0x1000;
  static constexpr uint32_t DATA_WORDS = 64;
  static constexpr uint32_t MATH_CMD  = 0x2000;
  static constexpr uint32_t MATH_RES_LO = 0x2004;
  static constexpr uint32_t MATH_RES_HI = 0x2008;

  MathCore math;

  void reset();
  void load_program(const uint32_t* words, std::size_t n);

  uint32_t load32(uint32_t addr, Fault& f);
  void store32(uint32_t addr, uint32_t val, Fault& f);

  /** Advance math core one cycle (call each CPU step). */
  void tick_peripherals() { math.tick(); }

private:
  std::array<uint32_t, PROG_WORDS> prog_{};
  std::array<uint32_t, DATA_WORDS> data_{};
};

}  // namespace jowcpu
