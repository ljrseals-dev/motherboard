# System Block Diagram — Proposed Architecture

**Document:** JOWIPHON-MB-01 / architecture  
**Classification:** PROPOSED  
**Target:** LLVM agentic operating system host platform

> AI-generated illustrations in `docs/images/` are conceptual only.

## High-level architecture

```mermaid
flowchart TB
    P[Power Input]
    PM[Power Management and VRMs]
    CPU[Host CPU / SoC<br/>LLVM runtime · agent orchestration]
    RAM[System Memory<br/>High-bandwidth DRAM]
    GPU[Optional Accelerator<br/>GPU / NPU for agent inference]
    NET[Ethernet / Networking]
    STO[Storage Interfaces<br/>NVMe]
    BMC[Board Management Controller]
    FAN[Fan and Thermal Control]
    DBG[Debug and Recovery Interfaces]

    P --> PM
    PM --> CPU
    PM --> RAM
    PM --> GPU
    PM --> BMC
    CPU <--> RAM
    CPU <--> GPU
    CPU <--> NET
    CPU <--> STO
    BMC <--> NET
    BMC --> FAN
    BMC --> DBG
```

## Architecture rules

1. Select the host processor **before** defining its memory and high-speed I/O topology.
2. Treat the BMC as a separate management subsystem.
3. Do **not** assume the AST2500 is the host processor.
4. Do **not** assume PCIe, NVLink, Ethernet, or memory connections without supporting component documentation and board evidence.
5. Mark optional accelerators as optional until their electrical and mechanical requirements are established.

## LLVM / agentic OS mapping (proposed)

| Hardware domain | Agentic OS role |
|---|---|
| Host CPU / SoC | LLVM compilation pipeline, agent orchestration, runtime |
| High-bandwidth memory | Working set for large IR graphs, agent context |
| Optional accelerator | Inference for code agents, vector search, embeddings |
| Networking | Distributed agent coordination, model / artifact fetch |
| Storage (NVMe) | Persistent IR caches, agent memory, artifact store |
| BMC | Out-of-band health, thermal, recovery independent of host OS |

## Evidence status

| Element | Status |
|---|---|
| Block diagram topology | PROPOSED |
| Specific CPU/SoC identity | NOT VERIFIED |
| Accelerator presence / type | PROPOSED (optional) |
| BMC identity | NOT VERIFIED (AST2500 is reference only) |
| Interconnect speeds / protocols | NOT VERIFIED |

