#pragma once
#include <cstdint>
#include <string_view>

namespace jowcpu {

enum class Fault : uint8_t {
  None = 0,
  Memory,
  UnsupportedOpcode,
  Unaligned,
  Halt  // EBREAK
};

inline const char* fault_name(Fault f) {
  switch (f) {
    case Fault::None: return "none";
    case Fault::Memory: return "memory";
    case Fault::UnsupportedOpcode: return "unsupported_opcode";
    case Fault::Unaligned: return "unaligned";
    case Fault::Halt: return "halt";
  }
  return "?";
}

}  // namespace jowcpu
