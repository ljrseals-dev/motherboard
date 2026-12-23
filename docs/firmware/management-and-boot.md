# Firmware and Board Management

**Document:** JOWIPHON-MB-01 / firmware  
**Classification:** PROPOSED  

## Required firmware domains

- Boot and reset sequencing  
- BMC initialization  
- Sensor discovery  
- Fan control  
- Power-state management  
- Firmware recovery  
- Hardware fault reporting  
- Debug access  
- Secure update and rollback  

## Safety rule

> Firmware must **not** be flashed to unidentified hardware or through an unverified programming interface.

## LLVM agentic OS note

Host firmware / bootloader should preserve a clean path for an LLVM-centric userspace (or unikernel-style runtime) without assuming a particular commercial OS distribution. BMC firmware remains independent of host OS choice.

## Status

All firmware design and flash procedures: **NOT RUN**.

