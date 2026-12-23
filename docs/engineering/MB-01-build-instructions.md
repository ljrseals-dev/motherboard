# JOWIPHON-MB-01 — Engineering Build Instructions

**Target repository:** `ljrseals-dev/motherboard`  
**Hardware evidence repository:** `ljrseals-dev/verbose-octo-rotary-phone`  
**Reference investigation:** AST2500-A30X  
**Status:** PRELIMINARY ENGINEERING WORK INSTRUCTION — NOT FABRICATION-READY  
**Revision:** 0.1

## 1. Purpose and design boundary

This document defines the controlled path from architecture proposal to a fabricated, tested Jowiphon motherboard. It does not claim that a physical JOWIPHON-MB-01 board exists.

The AST2500-A30X is a reverse-engineering reference only. Do not assume that it is the target board, host processor, or a drop-in design. Record observed markings, package identifiers, connector positions, and measurements separately from hypotheses.

The target workload is an LLVM-oriented agentic operating system: compilation, code-agent execution, inference orchestration, storage, and remote management. Hardware selection must be derived from measured workload requirements rather than aspirational labels.

## 2. Design-freeze gates

| Gate | Required output | Exit condition |
|---|---|---|
| G0 — Requirements | Workload, enclosure, power source, environment, serviceability | Requirements approved |
| G1 — Evidence | Board photos, chip markings, datasheets, measurements | Every factual claim traceable |
| G2 — Architecture | CPU/SoC, memory, I/O, BMC, storage, accelerator decisions | Interfaces and ownership documented |
| G3 — Electrical | Schematics, rail table, sequencing, protection | ERC clean; calculations reviewed |
| G4 — PCB | Stack-up, constraints, layout, mechanical drawing | DRC clean; SI review complete |
| G5 — Prototype | Fabrication and assembly package | Fabricator/assembler acceptance |
| G6 — Bring-up | Safe power-on and subsystem results | All critical tests pass |
| G7 — Characterization | Thermal, power, performance, reliability | Results meet approved limits |
| G8 — Release | Reproducible manufacturing and validation package | Acceptance matrix signed |

No gate may be silently skipped. If evidence is missing, record **INSUFFICIENT_EVIDENCE** or **NOT VERIFIED** rather than inferring a pass.

## 3. System requirements worksheet

Before selecting silicon, complete these requirements:

| Requirement | Value / decision | Evidence / owner |
|---|---|---|
| Primary form factor and board dimensions | TBD | Mechanical envelope |
| Host CPU/SoC family | TBD | Workload and vendor documentation |
| Memory technology and capacity | TBD | CPU memory-controller support |
| Accelerator requirement | Optional / TBD | Measured inference workload |
| Storage capacity and interface | TBD | Workload and device compatibility |
| Network interfaces and speed | TBD | Use-case requirements |
| BMC / out-of-band management | TBD | Management requirements |
| Input power source and range | TBD | System power budget |
| Cooling method and ambient range | TBD | Thermal budget |
| Expansion and debug connectors | TBD | Serviceability requirements |
| Firmware recovery method | TBD | Recovery threat model |
| Operating system / boot target | TBD | Platform compatibility |

Do not fill TBD fields with generic values. A decision must cite a datasheet, specification, measurement, or explicit project requirement.

## 4. Component qualification

For each candidate part, create a record containing:

- Manufacturer and exact orderable part number.
- Package and footprint source.
- Datasheet URL, revision/date, and locally stored copy.
- Absolute maximum ratings and recommended operating conditions.
- Power rails, sequencing, reset, clock, and boot requirements.
- Supported memory and I/O interfaces.
- Thermal limits and package thermal data.
- Lifecycle / availability and approved alternatives.
- Design risks, errata, and unresolved questions.

**AST2500 rule:** Treat the AST2500 as a candidate BMC only if physical identification and board evidence support that identification. Do not infer its connections or firmware configuration from a board photograph alone.

## 5. Electrical design workflow

1. Freeze the component candidate set and interface requirements.
2. Build a rail inventory directly from component documentation.
3. Calculate worst-case and typical load per rail, including startup and transient behavior.
4. Select regulators against voltage tolerance, current, transient response, efficiency, thermal, and sequencing requirements.
5. Design input protection, reverse-polarity protection where applicable, overcurrent protection, and monitoring.
6. Define reset dependencies, clock sources, power-good signals, and recovery behavior.
7. Review decoupling, return paths, ground strategy, connector ratings, copper capacity, and test points.
8. Run ERC and independent schematic review.
9. Record calculations and assumptions in versioned design notes.

Do not energize a board using unverified rail values. Absolute maximum ratings are not operating targets.

## 6. PCB and signal-integrity workflow

- Obtain the actual PCB fabricator stack-up before calculating trace geometry.
- Define layer count, dielectric material/thickness, copper weight, finished thickness, and impedance constraints.
- Assign net classes from the exact interface specifications and vendor layout guides.
- Preserve reference-plane continuity and controlled return paths.
- Apply differential-pair width, spacing, skew, length, via, and connector constraints from the relevant interface documentation.
- Review high-speed lane topology and clock routing with the selected processor/controller vendor guidance.
- Complete DRC and design-specific SI review before fabrication release.
- Archive native CAD source, fabrication outputs, drill files, assembly outputs, and constraint files.

No universal trace width, differential impedance, skew, or layer count is prescribed here; those depend on the actual interface and stack-up.

## 7. Thermal and mechanical workflow

1. Build a component power-dissipation table for idle, nominal, and worst-case workload.
2. Identify package thermal limits and applicable thermal resistances.
3. Define heatsink, interface material, airflow path, fan control, and enclosure restrictions.
4. Estimate junction temperature using a documented thermal model; do not treat a first-order calculation as final validation.
5. Model component interactions and recirculation where geometry warrants it.
6. Define sensor locations and thermal shutdown behavior.
7. Validate with calibrated sensors under repeatable ambient and workload conditions.

First-order estimate:

`T_j \approx T_a + P_{diss}R_{\theta,JA}`

This estimate is only valid when the selected thermal resistance matches the actual mounting and cooling conditions. Use a suitable detailed model and measurements for final acceptance.

## 8. Manufacturing and assembly

### Fabrication release package
- Approved schematic and PCB revision.
- Gerber or ODB++ outputs and drill files.
- Stack-up and impedance requirements.
- Board outline, thickness, finish, copper weights, and tolerances.
- Fabrication notes and controlled drawing.

### Assembly release package
- BOM with manufacturer part numbers and approved alternates.
- Pick-and-place centroid data.
- Assembly drawings and polarity/orientation notes.
- Stencil and paste requirements where applicable.
- Special handling / moisture sensitivity notes.
- Inspection criteria and rework restrictions.

### Incoming and assembly inspection
- Verify board revision and fabrication lot.
- Inspect dimensions, finish, drill quality, and visible defects.
- Verify part number, package, orientation, and substitutions.
- Perform optical/X-ray inspection where warranted by package type.
- Record defects, rework, and nonconformances.

## 9. Safe electrical bring-up

**Only qualified personnel using appropriate laboratory equipment should perform board power-on.**

1. Inspect the unpowered assembly and confirm revision.
2. Check input polarity, resistance to ground, and likely shorts using the approved procedure.
3. Confirm bench supply voltage/current limits from the approved input specification.
4. Apply power with current limiting and monitor input current.
5. Verify each rail at designated test points against its approved tolerance.
6. Confirm sequencing, power-good, reset, clocks, and standby behavior.
7. Stop and remove power on unexpected current, heating, smell, noise, or out-of-tolerance rail.
8. Capture instrument settings, measured values, photographs, and serial/revision identifiers.

Never probe unknown pins or inject voltage into an unidentified connector.

## 10. Functional bring-up order

- BMC standby and management access.
- Host power sequencing and reset release.
- CPU/SoC boot and firmware console.
- Memory training and memory test.
- PCIe / high-speed link enumeration as applicable.
- Storage discovery and sustained I/O.
- Ethernet link, throughput, and error counters.
- Sensors, fans, and thermal policy.
- Firmware update and recovery path.
- Full workload smoke test using the intended LLVM compile and agent orchestration workloads.

Record both successful and failed attempts. A host-side simulation does not prove hardware functionality.

## 11. Performance and thermal tuning

Tuning begins only after stock configuration passes bring-up and the baseline is recorded.

| Domain | Baseline and tuned measurements | Guardrails |
|---|---|---|
| CPU | Frequency, utilization, package power, temperature, throughput | Vendor operating limits |
| Memory | Rate, timings, bandwidth, latency, corrected/uncorrected errors | Qualified memory support |
| Accelerator | Utilization, throughput, memory use, temperature | Vendor limits and supported firmware |
| Power | Input power, rail behavior, efficiency, transient response | Regulator and component ratings |
| Cooling | Ambient, inlet/outlet, fan RPM, component temperatures | Junction and acoustic limits |
| Network | Throughput, latency, drops, CRC/errors | Interface and PHY specifications |
| Storage | Throughput, latency, endurance indicators, errors | Device specifications |

Tuning protocol:

1. Record firmware, board revision, component revisions, ambient temperature, and operating profile.
2. Run a repeatable stock baseline at idle and under representative workloads.
3. Change one parameter at a time.
4. Repeat the same test and compare against baseline.
5. Monitor errors, throttling, power, and temperature.
6. Revert any setting that exceeds vendor limits or reduces stability.
7. Store final configuration and raw logs with the test report.

No unsupported voltage modification or overclock is authorized by this document.

## 12. Evidence and release records

Use these classifications consistently:

- **VERIFIED:** direct measurement or reproducible test with method and output.
- **DOCUMENTED:** authoritative external documentation, not independently measured.
- **INFERRED:** hypothesis requiring confirmation.
- **PROPOSED:** design decision not yet realized.
- **NOT VERIFIED:** insufficient evidence.
- **NOT RUN:** required test not executed.
- **INSUFFICIENT_EVIDENCE:** requested conclusion cannot be established from available material.

Every test record must include board serial/revision, date, operator, equipment and calibration status, procedure revision, environment, exact commands/settings, raw output, result, and deviations.

## 13. Current project status

| Deliverable | Current status |
|---|---|
| Architecture narrative and diagrams | PROPOSED |
| Exact CPU/SoC and memory selection | NOT VERIFIED |
| Component-qualified BOM | NOT READY |
| Electrical schematic and real rail table | NOT RUN |
| PCB CAD and stack-up | NOT RUN |
| Fabrication / assembly | NOT RUN |
| Physical bring-up | NOT RUN |
| Thermal validation | NOT RUN |
| Performance tuning | NOT RUN |

**Release decision: NOT FABRICATION-READY.** This document is an engineering work instruction, not a released design package.
