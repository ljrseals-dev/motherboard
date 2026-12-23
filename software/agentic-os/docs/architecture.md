# Agentic OS Architecture

## 1. Kernel (C)

The kernel owns:

- Physical and virtual memory
- CPU scheduling and interrupts
- Device drivers and interrupt routing
- Capability or handle tables (isolation boundary)
- Minimal IPC primitives

It deliberately does **not** contain:

- Agent identity or goals
- LLVM IR parsing or JIT
- Policy engines that reason about tasks

Interface language: **C** (stable ABI, callable from C++23).

## 2. Agent Runtime (C++23)

The runtime is a privileged userspace service (or set of services) that:

- Creates and destroys **Agent** objects
- Allocates **Arena** memory with deterministic lifetimes
- Provides typed **Channel** message passing
- Enforces capability checks before cross-agent operations
- Integrates with the LLVM service for load / compile / execute

Modern C++23 features used intentionally:

- `std::expected` for fallible operations
- `std::span`, `std::string_view`
- Modules-ready headers (classic headers for portability)
- `constexpr` / `consteval` where validation can be static
- Coroutines (optional future path for async agent steps)

## 3. LLVM Service (C++23)

A long-lived service that:

- Accepts source or bitcode
- Runs optimization pipelines oriented to agent workloads (fast compile, good locality)
- Caches IR and object images
- Returns loadable images to the runtime

When full LLVM libraries are unavailable, the service degrades to a façade that records requests (development mode).

## 4. Agents

Agents are the unit of goal-directed work. Examples:

- `compile_agent` — drives LLVM pipelines for user projects
- `orchestrator_agent` — decomposes goals into sub-agents
- `inference_agent` — optional accelerator offload
- `recovery_agent` — cooperates with BMC / out-of-band management

Agents never issue raw MMIO; they request resources through the runtime.

## 5. Laptop vs. server policy

The same binaries run on both. Runtime policies differ:

- Server: maximise throughput, keep accelerators warm
- Laptop: duty-cycle agents, aggressive idle, respect thermal and battery signals from the BMC / EC
