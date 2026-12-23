# PCB Stack-up — Proposed Requirements

**Document:** JOWIPHON-MB-01 / pcb  
**Classification:** PROPOSED  

## Design package contents (required at freeze)

- Schematic source files  
- PCB layout source files  
- Fabrication outputs  
- Assembly outputs  
- Bill of materials  
- Layer stack-up  
- Net classes and routing constraints  
- Connector and mechanical drawings  
- Design-rule-check reports  

## Stack-up principles

1. Layer count and materials are chosen after interface data rates and impedance targets are known.  
2. Reference planes must provide continuous return paths for high-speed differential pairs.  
3. Fabricator-validated stack-up documents are the source of truth for impedance geometry.  
4. Do not invent universal trace widths or dielectric constants.

## Status

PCB stack-up, materials, and impedance targets: **NOT RUN**.

