# JOWIPHON-MB-01 — Engineering Diagram Set

**Revision:** 0.1  
**Classification:** CONCEPTUAL / PROPOSED  
**Important:** These are architecture diagrams, not electrical schematics, PCB layout, pinout, or evidence of an existing physical board. All component-level connections remain TBD until qualified parts are selected.

## 1. System architecture

```mermaid
flowchart TB
  PWR[Power input and protection]
  PM[Power conversion and monitoring]
  HOST[Host CPU / SoC]
  MEM[System memory]
  ACC[Optional accelerator]
  STO[Storage]
  NET[Networking]
  BMC[Independent BMC / management]
  COOL[Fan and thermal controls]
  DBG[Debug and recovery]

  PWR --> PM
  PM --> HOST
  PM --> MEM
  PM --> ACC
  PM --> STO
  PM --> NET
  PM --> BMC
  HOST <--> MEM
  HOST <--> ACC
  HOST <--> STO
  HOST <--> NET
  BMC --> COOL
  BMC <--> DBG
  BMC -. management path .-> HOST
```

## 2. Power-tree concept

```mermaid
flowchart TD
  IN[Input connector]
  PROT[Input protection]
  CONV[Intermediate conversion]
  CPU[CPU / SoC regulator]
  DRAM[Memory regulators]
  AUX[Auxiliary rails]
  BMC[BMC standby / run rails]
  IO[Peripheral and I/O rails]
  SENSE[Voltage / current / temperature monitoring]

  IN --> PROT --> CONV
  CONV --> CPU
  CONV --> DRAM
  CONV --> AUX
  AUX --> BMC
  AUX --> IO
  SENSE -. observe .-> CPU
  SENSE -. observe .-> DRAM
  SENSE -. observe .-> AUX
```

Rail voltages, current limits, regulator part numbers, sequencing, and protection thresholds are intentionally unspecified until component documentation is available.

## 3. Boot and management sequence

```mermaid
sequenceDiagram
  participant PSU as Power source
  participant PM as Power management
  participant BMC as BMC
  participant HOST as Host processor
  participant FW as Host firmware
  participant OS as Agentic OS

  PSU->>PM: Input power
  PM->>BMC: Standby supply (if designed)
  BMC->>PM: Request / authorize host power
  PM->>HOST: Sequenced rails and reset control
  HOST->>FW: Reset release and boot
  FW->>HOST: Memory and platform initialization
  HOST->>OS: Boot handoff
  OS->>BMC: Optional health / telemetry interface
  BMC-->>OS: Management events
```

This sequence is a logical model only. Actual signal polarity, ownership, standby behavior, and ordering must follow selected component specifications.

## 4. PCB layer and routing concept

```mermaid
flowchart TB
  L1[Top: components and signal routing]
  L2[Reference plane: ground]
  L3[Inner signal / routing]
  L4[Power distribution plane]
  L5[Reference plane: ground]
  L6[Bottom: components and signal routing]

  L1 --- L2 --- L3 --- L4 --- L5 --- L6
```

The six-layer stack shown is illustrative only, not a recommendation or frozen stack-up. The fabricator and interface requirements determine the final stack.

## 5. Thermal airflow concept

```mermaid
flowchart LR
  AIR[Cool air intake] --> CPU[CPU / SoC heatsink]
  AIR --> VRM[VRM cooling region]
  CPU --> EXH[Warm-air exhaust]
  VRM --> EXH
  MEM[Memory cooling] --> EXH
  ACC[Optional accelerator cooling] --> EXH
  FAN[Fan controller] -. control .-> AIR
  SENS[Temperature sensors] -. feedback .-> FAN
```

Actual fan placement, direction, impedance, heatsink, thermal interface, and enclosure behavior must be established by mechanical CAD and thermal validation.

## 6. Evidence boundary

- This file is **PROPOSED** architecture.
- AI-generated images are illustrative artwork only.
- Do not convert these logical blocks into a fabricated netlist without exact part numbers, pin assignments, electrical constraints, and review.
- Link physical reference photographs and measurements from the evidence repository with provenance; do not treat concept art as physical evidence.
