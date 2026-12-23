#include "jowcpu/memory.hpp"

namespace jowcpu {

void Memory::reset() {
  prog_.fill(0);
  data_.fill(0);
  math.reset();
}

void Memory::load_program(const uint32_t* words, std::size_t n) {
  for (std::size_t i = 0; i < n && i < PROG_WORDS; ++i) prog_[i] = words[i];
}

uint32_t Memory::load32(uint32_t addr, Fault& f) {
  if (addr & 3) { f = Fault::Unaligned; return 0; }
  if (addr >= PROG_BASE && addr < PROG_BASE + PROG_WORDS * 4)
    return prog_[(addr - PROG_BASE) >> 2];
  if (addr >= DATA_BASE && addr < DATA_BASE + DATA_WORDS * 4)
    return data_[(addr - DATA_BASE) >> 2];
  if (addr == MATH_CMD) return math.status_word();
  if (addr == MATH_RES_LO) return math.result_lo();
  if (addr == MATH_RES_HI) return math.result_hi();
  f = Fault::Memory;
  return 0;
}

void Memory::store32(uint32_t addr, uint32_t val, Fault& f) {
  if (addr & 3) { f = Fault::Unaligned; return; }
  if (addr >= PROG_BASE && addr < PROG_BASE + PROG_WORDS * 4) {
    prog_[(addr - PROG_BASE) >> 2] = val;
    return;
  }
  if (addr >= DATA_BASE && addr < DATA_BASE + DATA_WORDS * 4) {
    data_[(addr - DATA_BASE) >> 2] = val;
    return;
  }
  if (addr == MATH_CMD) {
    math.issue(val);
    return;
  }
  f = Fault::Memory;
}

}  // namespace jowcpu
