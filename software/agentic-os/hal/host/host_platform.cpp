#include "jowiphon/hal.hpp"

namespace jowiphon::hal {

Result<std::vector<DeviceInfo>> HostPlatform::enumerate() {
    return std::vector<DeviceInfo>{
        {"cpu0", DeviceClass::Cpu, "Host logical CPU (mock)", true},
        {"mem0", DeviceClass::Memory, "Host RAM (mock)", true},
        {"nvme0", DeviceClass::Storage, "Mock NVMe namespace", true},
        {"eth0", DeviceClass::Network, "Mock Ethernet", true},
        {"bmc0", DeviceClass::Bmc, "Mock BMC (not AST2500)", true},
        {"accel0", DeviceClass::Accelerator, "Optional accelerator (absent)", false},
    };
}

Result<std::uint64_t> HostPlatform::memory_bytes() {
    // Report a conservative mock figure; real systems would query sysconf/sysctl.
    return std::uint64_t{16ULL * 1024 * 1024 * 1024};  // 16 GiB mock
}

}  // namespace jowiphon::hal
