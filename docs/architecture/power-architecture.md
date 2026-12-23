# Power Architecture — Proposed

**Document:** JOWIPHON-MB-01 / power  
**Classification:** PROPOSED  

## Power tree (conceptual)

```mermaid
flowchart TD
    INPUT[DC Power Input]
    PROTECT[Input Protection]
    CONVERT[Main Conversion Stage]
    VRM[CPU / SoC VRM]
    MEM[Memory Regulators]
    AUX[Auxiliary Regulators]
    BMC[BMC Supply]
    IO[I/O Supplies]
    MON[Voltage and Current Monitoring]

    INPUT --> PROTECT
    PROTECT --> CONVERT
    CONVERT --> VRM
    CONVERT --> MEM
    CONVERT --> AUX
    AUX --> BMC
    AUX --> IO
    MON -. monitors .-> VRM
    MON -. monitors .-> MEM
    MON -. monitors .-> AUX
```

## Required power-engineering work (checklist)

- [ ] Identify every required voltage rail from the selected component datasheets  
- [ ] Calculate maximum and typical current demand  
- [ ] Calculate regulator efficiency and thermal dissipation  
- [ ] Define power sequencing and reset dependencies  
- [ ] Define overcurrent, undervoltage, and overtemperature protection  
- [ ] Calculate connector and copper current capacity  
- [ ] Document grounding, return paths, and decoupling requirements  
- [ ] Validate startup, shutdown, transient response, and fault behavior  

## Critical rule

> Do **not** assign generic voltage values to unknown components. Actual rail values must come from the selected processor, memory, controller, and peripheral specifications.

## Status

All rail values, sequencing tables, and protection thresholds remain **NOT VERIFIED** until component selection is frozen and datasheets are recorded under `evidence/datasheets/`.

