# JOS-01 — Repository Discovery and Dependency Inventory

**Date:** 2026-12-23  
**Agent:** Autonomous engineering pass for JOWIPHON-OS-01  
**Primary target:** `software/agentic-os/` in the motherboard package

## Public ljrseals-dev repositories inspected

| Repository | Role for Jowiphon OS | License (public) | Integration posture |
|---|---|---|---|
| [ljrseals-dev/DualBrain](https://github.com/ljrseals-dev/DualBrain) | Orchestration: Brain-C (policy) / Brain-L (generation), gated pipeline, HierarchicalMemory hook | MIT (assumed from ecosystem; verify LICENSE on clone) | **Adapter** — C++ runtime calls conceptual DualBrain roles; Python engine remains external |
| [ljrseals-dev/5-Senses](https://github.com/ljrseals-dev/5-Senses) | Classical offline intelligence: Hopfield, expert rules, BM25 archive, truth-status | MIT (verify) | **Adapter** — hierarchical memory + retrieval interface; no wholesale Python embed |
| [ljrseals-dev/secure-llm](https://github.com/ljrseals-dev/secure-llm) | Secure model serving concepts, AES-GCM weight protection, threat models | Research monograph | **Concepts only** — security design notes, not binary import |
| [ljrseals-dev/dc-sdk](https://github.com/ljrseals-dev/dc-sdk) | Platform separation; documents **Zero** x86-64 NASM kernel/runtime for host/QEMU | MIT | **Reference** — host simulation philosophy; not merged as SH-4/KOS code |
| [ljrseals-dev/CPU](https://github.com/ljrseals-dev/CPU) (Neuro-Silica) | AArch64 functional simulation research | MIT | **Reference only** — incomplete ISA; not a production kernel |

## Not found as public repositories (as of this audit)

| Name in prompt | Status |
|---|---|
| ljrseals-dev/Qsl | **NOT FOUND** public — no matching kernel repository under that name |
| ljrseals-dev/StackAlign | Referenced inside DualBrain (sandbox/BRICKS-64); standalone public repo not confirmed |
| ljrseals-dev/hierarchical-memory-agent | **NOT FOUND** public under that exact name |
| ljrseals-dev/5-Senses-LeWM | **NOT FOUND** public |
| ljrseals-dev/5-Senses--defensive-harness | **NOT FOUND** public |
| ljrseals-dev/llama32-1b-arch | **NOT FOUND** public |
| ljrseals-dev/coding-agent | **NOT FOUND** public |
| ljrseals-dev/apple-cider | **NOT FOUND** public |

## Consequence for kernel engineering (JOS-02)

Without a public Qsl kernel source tree, this milestone **does not claim** Qsl ABI compatibility.  
Kernel boundary remains the **host simulation ABI** already present in `kernel/kernel_stubs.c` + `include/jowiphon/kernel_abi.h`, extended with clearer process/thread and capability semantics.

Physical boot on AST2500-A30X or any Jowiphon board: **NOT RUN** / **NOT CLAIMED**.

## Book / monograph references

| Work | Availability | Use |
|---|---|---|
| Secure LLM Engineering with Fast-Weight Foundations (ljrseals-dev/secure-llm) | Public repo monograph | Security architecture concepts only; no invented page citations |
| Classical AI / 5-Senses design | Public README + code | Offline-first intelligence, truth-status discipline |

No fabricated quotations or page numbers.

## Dependency inventory (this package)

| Dependency | Required | Notes |
|---|---|---|
| C11 compiler | Yes | Kernel stubs, boot |
| C++23 compiler (GCC 13+ / Clang 17+) | Yes | Runtime, agents, intelligence |
| CMake ≥ 3.25 | Yes | Build |
| LLVM libraries | Optional | Façade works without; real compile needs system LLVM |
| DualBrain / 5-Senses Python | Optional external | Not vendored; adapters only |
