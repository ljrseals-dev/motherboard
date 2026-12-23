#pragma once
/**
 * Hardware Abstraction Layer — host mock backend (C++23).
 * Classification: SIMULATED. Does not claim AST2500-A30X register access.
 */
#include "types.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace jowiphon::hal {

enum class DeviceClass {
    Cpu,
    Memory,
    Storage,
    Network,
    Sensor,
    Bmc,
    Accelerator,
    Unknown
};

struct DeviceInfo {
    std::string id;
    DeviceClass cls = DeviceClass::Unknown;
    std::string description;
    bool present = false;
};

class Platform {
public:
    virtual ~Platform() = default;
    virtual Result<std::vector<DeviceInfo>> enumerate() = 0;
    virtual Result<std::uint64_t> memory_bytes() = 0;
    virtual StringView name() const = 0;
};

/** Host development mock — reports synthetic devices. */
class HostPlatform final : public Platform {
public:
    Result<std::vector<DeviceInfo>> enumerate() override;
    Result<std::uint64_t> memory_bytes() override;
    StringView name() const override { return "host-mock"; }
};

}  // namespace jowiphon::hal
