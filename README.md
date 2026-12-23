# Jowiphon Motherboard (JOWIPHON-MB-01)

**Project:** Jowiphon  
**Evidence repository:** [ljrseals-dev/verbose-octo-rotary-phone](https://github.com/ljrseals-dev/verbose-octo-rotary-phone)  
**Engineering reference:** AST2500-A30X motherboard investigation  
**Document type:** Preliminary motherboard design and manufacturing work instruction  
**Status:** Architecture proposal — component selection and electrical design require verification  
**Target workload:** LLVM-based agentic operating system (compilation, code agents, inference orchestration)

---

## Engineering objective

Develop a documented motherboard architecture and reproducible engineering process covering:

1. System architecture and component selection
2. Electrical power distribution and regulation
3. PCB stack-up and routing requirements
4. CPU, memory, storage, networking, and management interfaces
5. Thermal design and cooling calculations
6. Firmware and board-management integration
7. Manufacturing and assembly instructions
8. Electrical bring-up and validation
9. Performance and thermal tuning
10. Evidence capture and release acceptance

The existing AST2500-A30X board is an **investigation reference only**. Its components, routing, and electrical behavior must be identified from physical evidence before any design is claimed to reproduce or replace it.

> **Release principle:** The project may publish a proposed architecture before physical hardware exists, but it may not label that architecture as a manufactured, tested, or verified motherboard.

## Engineering build package

The detailed work instructions and conceptual engineering diagrams are maintained separately:

- [MB-01 Engineering Build Instructions](docs/engineering/MB-01-build-instructions.md) — requirements gates, component qualification, electrical design, PCB, manufacturing, safe bring-up, tuning, and evidence requirements.
- [MB-01 Engineering Diagrams](docs/diagrams/MB-01-engineering-diagrams.md) — system block diagram, conceptual power tree, boot/management sequence, illustrative PCB stack, and thermal airflow.
- [Component Specification Register](docs/engineering/component-specifications.md)
- [Manufacturing Instructions](docs/engineering/manufacturing-instructions.md)
- [Power Architecture](docs/architecture/power-architecture.md)
- [Tuning Procedure](docs/validation/tuning-procedure.md)
- [Release Acceptance Matrix](docs/validation/acceptance-matrix.md)

All architecture diagrams are **PROPOSED**. They are not electrical schematics, pinouts, PCB layouts, or proof of an existing physical board. Actual rail values, components, trace constraints, and dimensions remain TBD until supported by datasheets and design review.

---

## Concept artwork (AI-generated)

All images below are **AI-generated engineering concept art**. They are **not** photographs, verified schematics, or confirmed board layouts.

> **AI-GENERATED ENGINEERING CONCEPT — NOT A PHOTOGRAPH, VERIFIED SCHEMATIC, OR CONFIRMED JOWIPHON BOARD LAYOUT.**

### Proposed motherboard layout (concept)

![Motherboard concept](docs/images/motherboard-concept.jpg)

*Labeled zones: Host CPU/SoC, high-bandwidth DRAM, optional accelerator PCIe, BMC, VRMs, NVMe, Ethernet, debug.*

### System block diagram (concept)

![System block diagram](docs/images/system-block-diagram.jpg)

*Power → VRMs → Host CPU (LLVM runtime / agent orchestration), Memory, Optional accelerator, Networking, Storage, BMC, Debug.*

### Power delivery & thermal path (concept)

![Power & thermal concept](docs/images/power-thermal-concept.jpg)

*VRMs, power planes, heatsinks, airflow, thermal interface — educational illustration only.*

Additional educational concept panels:

| Image | Subject |
|---|---|
| [architecture-future-ready.png](docs/images/architecture-future-ready.png) | Future-ready architecture overview |
| [hardware-architecture-physics.png](docs/images/hardware-architecture-physics.png) | Hardware architecture & physics |
| [engineering-architecture-physics.png](docs/images/engineering-architecture-physics.png) | Engineering architecture & physics |
| [future-architecture-concept.png](docs/images/future-architecture-concept.png) | Future architecture concept |
| [architecture-physics-future-vision.png](docs/images/architecture-physics-future-vision.png) | Consolidated physics & vision |

---

## Repository map

```text
motherboard/
├── README.md
├── docs/
│   ├── architecture/
│   ├── diagrams/
│   │   └── MB-01-engineering-diagrams.md
│   ├── engineering/
│   │   └── MB-01-build-instructions.md
│   ├── firmware/
│   ├── images/
│   └── validation/
├── evidence/
│   ├── datasheets/
│   ├── measurements/
│   ├── photos/
│   └── test-reports/
├── hardware/
│   ├── bom/
│   ├── fabrication/
│   ├── pcb/
│   └── schematics/
└── software/
    └── agentic-os/
```

---

## Evidence classification

| Classification | Meaning |
|---|---|
| **VERIFIED** | Supported by direct measurements or reproducible tests |
| **DOCUMENTED** | Supported by a reliable source but not independently measured |
| **INFERRED** | Engineering hypothesis requiring confirmation |
| **PROPOSED** | New design decision, not an existing hardware fact |
| **NOT VERIFIED** | Insufficient evidence |
| **NOT RUN** | Required test has not been performed |
| **INSUFFICIENT_EVIDENCE** | Available evidence cannot support the requested conclusion |

AI-generated motherboard illustrations are **conceptual engineering artwork**. They must never be represented as photographs, PCB layouts, or verified schematics of a physical board.

## Current hardware status

| Item | Status |
|---|---|
| Architecture proposal | **PROPOSED** |
| Component selection | **NOT VERIFIED** — requires datasheets |
| Electrical schematic / PCB CAD | **NOT RUN** |
| Power tree with real rail values | **NOT RUN** |
| Thermal calculations with measured loads | **NOT RUN** |
| Fabrication / assembly | **NOT RUN** |
| Electrical bring-up | **NOT RUN** |
| Performance / thermal tuning | **NOT RUN** |

**Overall:** DOCUMENTATION / ARCHITECTURE PROPOSAL. NOT FABRICATION-READY.

## Relation to parent investigation

This package is a **forward-looking design specification** derived from the evidence-led investigation in [verbose-octo-rotary-phone](https://github.com/ljrseals-dev/verbose-octo-rotary-phone). Physical reference photographs and board-identification evidence belong in that repository's evidence locker. No claim is made that the proposed architecture reproduces the AST2500-A30X.

## Software: LLVM Agentic Operating System

Companion software lives under [`software/agentic-os/`](software/agentic-os/).

| Layer | Language | Role |
|---|---|---|
| Kernel ABI & boot glue | **C** | Resource ownership, capabilities, IPC stubs |
| Agent runtime | **C++23** | Agents, arenas, channels, cooperative scheduling |
| LLVM service | **C++23** | Compilation façade / IR cache (optional full LLVM) |
| System agents | **C++23** | Orchestrator, compile agent examples |

The kernel remains a classical resource kernel. Agentic behaviour and LLVM-native execution live *above* it in the runtime. The same stack targets the Jowiphon motherboard and laptop form-factors (policy differs: throughput vs. power).

Build (host development):

```bash
cd software/agentic-os
cmake -S . -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build
./build/jow_demo
```

Status: **PROPOSED** reference implementation — host façade only; not a production OS or proof of motherboard bring-up.

## License

See repository LICENSE. Concept images carry the mandatory AI-generated disclaimer.
