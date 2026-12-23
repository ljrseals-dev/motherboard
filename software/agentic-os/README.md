# Jowiphon Agentic OS — LLVM-First Runtime (JOWIPHON-OS-01)

**Status:** Functioning host-side software skeleton — **IMPLEMENTED / TESTED** where listed; physical board boot **NOT RUN**.

## Mission

Complete the motherboard software foundation as an **LLVM-native agentic computing platform**:

- Classical kernel ABI (host simulation; Qsl public source **not found**)
- C++23 agent runtime with cooperative multi-agent orchestration
- Hierarchical memory (5-Senses / DualBrain concepts)
- Host HAL mock (no invented PCIe/AST2500 registers)
- Capability-based security gate
- LLVM compilation service façade (optional real LLVM)

## Kernel vs software (contrast)

| Layer | Language | Reality in this package |
|-------|----------|-------------------------|
| Kernel ABI | C | Host stubs — **not** a bootable kernel |
| HAL | C++23 | Host mock devices only |
| Runtime + agents | C++23 | Working multi-agent demo |
| LLVM service | C++23 | Façade; records jobs without requiring system LLVM |
| Intelligence | C++23 | Hierarchical memory implemented; DualBrain/5-Senses as external adapters |

## Build & test

```bash
cmake -S . -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build --output-on-failure
./build/jow_integration   # 5 agents: orchestrator, compile, monitor, memory, diagnostic
```

## Provenance

See [docs/provenance/JOS-01-repository-discovery.md](docs/provenance/JOS-01-repository-discovery.md).

External sources used as **design authority**, not vendored wholesale:

- https://github.com/ljrseals-dev/DualBrain
- https://github.com/ljrseals-dev/5-Senses
- https://github.com/ljrseals-dev/secure-llm
- https://github.com/ljrseals-dev/dc-sdk (Zero host-kernel philosophy)

## Acceptance

[docs/validation/acceptance-matrix.md](docs/validation/acceptance-matrix.md)
