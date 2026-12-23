#include "jowcpu/math_core.hpp"
#include <cmath>
#include <cstdint>

namespace jowcpu {

void MathCore::reset() {
  op_a_ = op_b_ = 0;
  result_lo_ = result_hi_ = 0;
  busy_ = valid_ = false;
  cycles_left_ = 0;
  pending_op_ = 0;
}

void MathCore::issue(uint32_t store_word) {
  if (busy_) return;  // ignore while busy (sky130 semantics)
  uint8_t cmd = (store_word >> 16) & 0xF;
  uint16_t din = store_word & 0xFFFF;
  valid_ = false;

  switch (cmd) {
    case 0: break;  // idle / read lo
    case 1: op_a_ = (op_a_ & 0xFFFF0000u) | din; break;
    case 2: op_a_ = (op_a_ & 0x0000FFFFu) | (uint32_t(din) << 16); break;
    case 3: op_b_ = (op_b_ & 0xFFFF0000u) | din; break;
    case 4: op_b_ = (op_b_ & 0x0000FFFFu) | (uint32_t(din) << 16); break;
    case 5:  // ALU execute; op in din[3:0]
      alu_op_ = din & 0xF;
      pending_op_ = 5;
      cycles_left_ = 2;  // result two edges later (approx)
      busy_ = true;
      break;
    case 6: case 7: case 8:  // CORDIC variants — same software model
      pending_din_ = din;
      pending_op_ = 6;
      cycles_left_ = 17;
      busy_ = true;
      break;
    case 9: break;  // read hi
    default: break;
  }
}

void MathCore::tick() {
  if (!busy_) return;
  if (--cycles_left_ > 0) return;
  busy_ = false;
  valid_ = true;
  if (pending_op_ == 5) finish_alu();
  else if (pending_op_ == 6) finish_cordic();
  pending_op_ = 0;
}

void MathCore::finish_alu() {
  int32_t a = static_cast<int32_t>(op_a_);
  int32_t b = static_cast<int32_t>(op_b_);
  uint32_t r = 0;
  switch (alu_op_) {
    case 0: r = uint32_t(a + b); break;
    case 1: r = uint32_t(a - b); break;
    case 2: r = op_a_ << (op_b_ & 31); break;
    case 3: r = op_a_ >> (op_b_ & 31); break;  // logical
    case 4: r = uint32_t(a >> (op_b_ & 31)); break;  // arithmetic
    case 5: r = op_a_ & op_b_; break;
    case 6: r = op_a_ | op_b_; break;
    case 7: r = op_a_ ^ op_b_; break;
    case 8: r = (a < b) ? 1 : 0; break;
    case 9: r = (op_a_ < op_b_) ? 1 : 0; break;
    default: r = 0; break;
  }
  result_lo_ = r & 0xFFFF;
  result_hi_ = (r >> 16) & 0xFFFF;
}

void MathCore::finish_cordic() {
  // Phase: one turn = 65536 steps. Output Q1.14-ish (÷16384).
  const double two_pi = 6.283185307179586;
  double angle = (double(pending_din_) / 65536.0) * two_pi;
  double s = std::sin(angle);
  double c = std::cos(angle);
  int32_t si = int32_t(std::lround(s * 16384.0));
  int32_t ci = int32_t(std::lround(c * 16384.0));
  // sky130: signed sine in high half, cosine in low half
  result_hi_ = uint16_t(si);
  result_lo_ = uint16_t(ci);
}

}  // namespace jowcpu
