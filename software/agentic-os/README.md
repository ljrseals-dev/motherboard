# Jowiphon Agentic OS — LLVM-First Runtime

**Project:** First LLVM Agentic Operating System (proposal)  
**Hardware target:** Jowiphon motherboard (JOWIPHON-MB-01) and portable / laptop form-factors  
**Software home:** `ljrseals-dev` ecosystem  
**Language policy:** C++23 for agent runtime & orchestration; C for kernel ABI, boot, and low-level interfaces  
**Status:** Architecture + reference implementation skeletons — **PROPOSED**, not production-ready

---

## Contrast: Kernel vs. Agentic Software Stack

| Layer | Role | Language | Responsibility |
|-------|------|----------|----------------|
| **Kernel** (host) | Resource ownership, isolation, scheduling, drivers, IPC | C (ABI + thin glue) | Physical memory, CPU time, devices, capabilities. Does *not* understand agents or LLVM IR. |
| **Agent Runtime** | First-class agent processes, capability tokens, sandboxing | C++23 | Lifecycle, memory arenas, message channels, policy |
| **LLVM Service** | Compilation, IR cache, JIT / AOT, optimization pipelines | C++23 (+ LLVM APIs) | Turn source / IR into executable agent images |
| **Agents** | User / system goals (compile, search, plan, act) | C++23 or IR | Domain logic; never own raw hardware |

**Design principle:** The kernel remains a classical resource kernel. Agentic behaviour lives *above* it. LLVM is the native currency of executable content; agents are capability-isolated execution contexts that consume and produce IR, binaries, and messages.

This deliberately contrasts with:

- A pure unikernel (everything is one address space) — we keep a real kernel boundary.
- A classical POSIX userspace that merely *hosts* agents as ordinary processes — agents receive first-class runtime support (arenas, typed channels, IR identity).
- An “AI OS” that replaces the kernel with a model — models run *as* agents under the runtime.

---

## Target platforms

1. **Jowiphon server / workstation board** (MB-01) — high-core CPU, large memory, optional accelerator for agent inference.
2. **Laptop / portable** — same software stack, power-aware runtime policies, reduced accelerator assumptions.

Hardware evidence and motherboard proposal live in the parent package (`docs/`, `hardware/`). This tree is the software counterpart.

---

## Directory map

```text
software/agentic-os/
├── README.md                 ← this file
├── docs/
│   └── architecture.md       ← kernel vs runtime vs LLVM service
├── include/jowiphon/         ← public headers (C and C++23)
├── kernel/                   ← C: syscall stubs, capability ABI, boot glue
├── runtime/                  ← C++23: agent runtime, arenas, channels
├── llvm_service/             ← C++23: compilation service façade
├── agents/                   ← example system agents
├── boot/                     ← early init sketches
└── tests/                    ← unit / smoke tests
```

---

## Build sketch (host development)

```bash
# Requires: C++23 compiler (GCC 13+ / Clang 17+), C11, CMake 3.25+
# Optional: LLVM development libraries for full llvm_service

cmake -S . -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build
```

A minimal CMakeLists.txt is included; full LLVM linkage is optional so the runtime can be built without a system LLVM.

---

## Evidence / status classification

| Component | Status |
|-----------|--------|
| Architecture narrative | PROPOSED |
| C / C++23 skeletons | PROPOSED reference code |
| Kernel ABI | PROPOSED (stubs only) |
| Real hardware bring-up | NOT RUN |
| LLVM integration (live) | NOT RUN — façade only |

AI concept images of the motherboard remain conceptual art; this software does not claim to run on a verified physical board yet.
