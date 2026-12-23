# Component Specification Register

**Document:** JOWIPHON-MB-01 / components  
**Classification:** PROPOSED / NOT VERIFIED  

Every component must have an engineering record before it is approved for a schematic freeze.

| Subsystem | Required specification | Acceptance evidence | Status |
|---|---|---|---|
| CPU / SoC | Exact part, package, power, interfaces | Manufacturer datasheet | NOT VERIFIED |
| BMC | Exact controller, firmware, interfaces | Datasheet and board evidence | NOT VERIFIED (AST2500 is reference only) |
| Memory | Type, capacity, speed, topology | Memory vendor specifications | NOT VERIFIED |
| Power | Input range, rail voltages, current limits | Power tree and regulator datasheets | NOT VERIFIED |
| Storage | Interface, lane count, connector | Controller and device specifications | PROPOSED |
| Networking | PHY/controller, speed, magnetics | Datasheets and schematic | PROPOSED |
| Cooling | Heat load, airflow, thermal limits | Thermal calculations and measurements | NOT RUN |
| PCB | Layer count, materials, impedance | Fabricator stack-up and constraints | NOT RUN |

> No component is approved based solely on visual resemblance.

## LLVM agentic OS considerations (proposed)

- Prefer CPUs/SoCs with strong single-thread and multi-thread performance for LLVM compilation pipelines.
- Memory capacity and bandwidth should support large intermediate representations and agent context windows.
- Optional accelerator selection should be driven by measured agent-inference workloads, not assumed presence.
- BMC must remain independent of host OS health for recovery and remote management.

