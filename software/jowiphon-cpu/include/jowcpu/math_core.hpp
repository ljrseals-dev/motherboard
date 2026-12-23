#pragma once
/**
 * Software model of sky130-math-core command interface.
 * cmd semantics follow the public README of itsjslee/sky130-math-core.
 */
#include "types.hpp"
#include <array>
#include <cstdint>

namespace jowcpu {

class MathCore {
public:
  void reset();
  /** Issue command: cmd in [19:16], din in [15:0] of a 32-bit store word. */
  void issue(uint32_t store_word);
  void tick();  // advance one cycle of pending work

  [[nodiscard]] bool busy() const { return busy_; }
  [[nodiscard]] bool valid() const { return valid_; }
  [[nodiscard]] uint16_t result_lo() const { return result_lo_; }
  [[nodiscard]] uint16_t result_hi() const { return result_hi_; }
  [[nodiscard]] uint32_t status_word() const {
    return (valid_ ? 2u : 0u) | (busy_ ? 1u : 0u);
  }

private:
  uint32_t op_a_ = 0, op_b_ = 0;
  uint16_t result_lo_ = 0, result_hi_ = 0;
  bool busy_ = false, valid_ = false;
  int cycles_left_ = 0;
  int pending_op_ = 0;  // 5=ALU, 6/7/8=CORDIC
  uint16_t pending_din_ = 0;
  uint8_t alu_op_ = 0;

  void finish_alu();
  void finish_cordic();
};

}  // namespace jowcpu
