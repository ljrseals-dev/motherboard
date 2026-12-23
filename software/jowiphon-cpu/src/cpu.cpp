#include "jowcpu/cpu.hpp"

namespace jowcpu {

void Cpu::reset() {
  x.fill(0);
  pc = 0;
  cycles = 0;
  fault = Fault::None;
  halted = false;
  mem.reset();
}

void Cpu::load_program(const uint32_t* words, std::size_t n) {
  mem.load_program(words, n);
}

bool Cpu::step() {
  if (halted || fault != Fault::None) return false;
  mem.tick_peripherals();
  Fault f = Fault::None;
  uint32_t inst = mem.load32(pc, f);
  if (f != Fault::None) { fault = f; return false; }
  uint32_t npc = pc + 4;
  if (!exec(inst)) {
    // exec sets fault or halted; restore PC on fault (Neuro-Silica style)
    if (fault != Fault::None && fault != Fault::Halt) {
      // pc stays at faulting instruction
    } else {
      pc = npc;
    }
    cycles++;
    return fault == Fault::None && !halted;
  }
  pc = npc;
  cycles++;
  return true;
}

void Cpu::run(int max_steps) {
  for (int i = 0; i < max_steps && step(); ++i) {}
}

bool Cpu::exec(uint32_t inst) {
  const uint32_t opcode = inst & 0x7F;
  const uint32_t rd = (inst >> 7) & 0x1F;
  const uint32_t funct3 = (inst >> 12) & 0x7;
  const uint32_t rs1 = (inst >> 15) & 0x1F;
  const uint32_t rs2 = (inst >> 20) & 0x1F;
  const uint32_t funct7 = (inst >> 25) & 0x7F;

  auto imm_i = [&]() -> int32_t {
    return int32_t(inst) >> 20;
  };
  auto imm_s = [&]() -> int32_t {
    int32_t v = int32_t((inst >> 7) & 0x1F) | int32_t((inst >> 25) << 5);
    return (v << 20) >> 20;
  };
  auto imm_b = [&]() -> int32_t {
    int32_t v = ((inst >> 8) & 0xF) << 1
              | ((inst >> 25) & 0x3F) << 5
              | ((inst >> 7) & 0x1) << 11
              | ((inst >> 31) & 0x1) << 12;
    return (v << 19) >> 19;
  };
  auto imm_u = [&]() -> uint32_t { return inst & 0xFFFFF000u; };
  auto imm_j = [&]() -> int32_t {
    int32_t v = ((inst >> 21) & 0x3FF) << 1
              | ((inst >> 20) & 0x1) << 11
              | ((inst >> 12) & 0xFF) << 12
              | ((inst >> 31) & 0x1) << 20;
    return (v << 11) >> 11;
  };

  switch (opcode) {
    case 0x37:  // LUI
      set_reg(rd, imm_u());
      return true;
    case 0x17:  // AUIPC
      set_reg(rd, pc + imm_u());
      return true;
    case 0x6F: {  // JAL
      set_reg(rd, pc + 4);
      pc = uint32_t(int32_t(pc) + imm_j() - 4);  // step will add 4 → net +imm
      // adjust: we return true and step adds 4, so set pc to target-4
      return true;
    }
    case 0x67: {  // JALR
      uint32_t t = (reg(rs1) + uint32_t(imm_i())) & ~1u;
      set_reg(rd, pc + 4);
      pc = t - 4;
      return true;
    }
    case 0x63: {  // branches
      int32_t a = int32_t(reg(rs1)), b = int32_t(reg(rs2));
      bool take = false;
      switch (funct3) {
        case 0: take = (a == b); break;  // BEQ
        case 1: take = (a != b); break;  // BNE
        case 4: take = (a < b); break;   // BLT
        case 5: take = (a >= b); break;  // BGE
        case 6: take = (reg(rs1) < reg(rs2)); break;  // BLTU
        case 7: take = (reg(rs1) >= reg(rs2)); break; // BGEU
        default: fault = Fault::UnsupportedOpcode; return false;
      }
      if (take) pc = uint32_t(int32_t(pc) + imm_b() - 4);
      return true;
    }
    case 0x03: {  // LOAD
      if (funct3 != 2) { fault = Fault::UnsupportedOpcode; return false; }  // LW only
      Fault f = Fault::None;
      uint32_t addr = reg(rs1) + uint32_t(imm_i());
      uint32_t v = mem.load32(addr, f);
      if (f != Fault::None) { fault = f; return false; }
      set_reg(rd, v);
      return true;
    }
    case 0x23: {  // STORE
      if (funct3 != 2) { fault = Fault::UnsupportedOpcode; return false; }  // SW only
      Fault f = Fault::None;
      uint32_t addr = reg(rs1) + uint32_t(imm_s());
      mem.store32(addr, reg(rs2), f);
      if (f != Fault::None) { fault = f; return false; }
      return true;
    }
    case 0x13: {  // OP-IMM
      int32_t imm = imm_i();
      uint32_t a = reg(rs1);
      uint32_t r = 0;
      switch (funct3) {
        case 0: r = a + uint32_t(imm); break;           // ADDI
        case 2: r = (int32_t(a) < imm) ? 1 : 0; break;  // SLTI
        case 3: r = (a < uint32_t(imm)) ? 1 : 0; break; // SLTIU
        case 4: r = a ^ uint32_t(imm); break;           // XORI
        case 6: r = a | uint32_t(imm); break;           // ORI
        case 7: r = a & uint32_t(imm); break;           // ANDI
        case 1: r = a << (imm & 31); break;             // SLLI
        case 5:
          if (funct7 == 0) r = a >> (imm & 31);
          else r = uint32_t(int32_t(a) >> (imm & 31));
          break;
        default: fault = Fault::UnsupportedOpcode; return false;
      }
      set_reg(rd, r);
      return true;
    }
    case 0x33: {  // OP
      uint32_t a = reg(rs1), b = reg(rs2);
      uint32_t r = 0;
      if (funct3 == 0 && funct7 == 0) r = a + b;
      else if (funct3 == 0 && funct7 == 0x20) r = a - b;
      else if (funct3 == 1) r = a << (b & 31);
      else if (funct3 == 2) r = (int32_t(a) < int32_t(b)) ? 1 : 0;
      else if (funct3 == 3) r = (a < b) ? 1 : 0;
      else if (funct3 == 4) r = a ^ b;
      else if (funct3 == 5 && funct7 == 0) r = a >> (b & 31);
      else if (funct3 == 5 && funct7 == 0x20) r = uint32_t(int32_t(a) >> (b & 31));
      else if (funct3 == 6) r = a | b;
      else if (funct3 == 7) r = a & b;
      else { fault = Fault::UnsupportedOpcode; return false; }
      set_reg(rd, r);
      return true;
    }
    case 0x73:  // SYSTEM
      if (inst == 0x00100073) {  // EBREAK
        fault = Fault::Halt;
        halted = true;
        return false;
      }
      fault = Fault::UnsupportedOpcode;
      return false;
    default:
      fault = Fault::UnsupportedOpcode;
      return false;
  }
}

}  // namespace jowcpu
