# JOWIPHON-OS-01 Acceptance Matrix

| Subsystem | Demonstration | Status |
|---|---|---|
| Kernel interface | `kernel_abi.h` + stubs; tests via runtime | **IMPLEMENTED** (host simulation) |
| Memory (arena) | `test_arena` | **TESTED** |
| Hierarchical memory | `test_memory` + memory agent | **TESTED** |
| Scheduler / multi-agent | `test_runtime`, `jow_integration` | **TESTED** |
| IPC | Channel create/send/recv stubs | **IMPLEMENTED** (stub delivery) |
| HAL | Host mock enumerate + memory_bytes | **TESTED** (SIMULATED) |
| LLVM | Façade compile + cache | **IMPLEMENTED** (façade; full LLVM **NOT RUN**) |
| Agent runtime | Spawn/step/lifecycle | **TESTED** |
| Orchestrator | Multi-agent demo | **TESTED** |
| Intelligence adapters | Hierarchical memory + DualBrain conceptual roles | **IMPLEMENTED** (adapters) |
| Security | Capability gate unit test | **TESTED** |
| Recovery | Documented only | **DOCUMENTED** / **NOT RUN** |
| Physical boot | AST2500 / Jowiphon board | **NOT RUN** |
| Qsl kernel ABI | Public source | **NOT FOUND** |

## Commands

```bash
cd software/agentic-os
cmake -S . -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build --output-on-failure
./build/jow_integration
```

Optional sanitizers: `-DJOW_ENABLE_ASAN=ON` / `-DJOW_ENABLE_UBSAN=ON`.
