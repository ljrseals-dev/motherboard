# Signal Topology — Proposed

**Document:** JOWIPHON-MB-01 / signal  
**Classification:** PROPOSED  

## Domains (conceptual)

| Domain | Typical interfaces (to be confirmed) | Status |
|---|---|---|
| Host CPU ↔ Memory | DDR / HBM channels | NOT VERIFIED |
| Host CPU ↔ Accelerator | PCIe / proprietary interconnect | PROPOSED (optional) |
| Host CPU ↔ Storage | PCIe NVMe | PROPOSED |
| Host CPU ↔ Networking | PCIe / integrated MAC + PHY | PROPOSED |
| BMC ↔ Host | LPC / eSPI / SMBus / MCTP | NOT VERIFIED |
| BMC ↔ Sensors / Fans | I²C / PWM | PROPOSED |
| Debug | JTAG / UART / dedicated recovery | PROPOSED |

## High-speed rules

1. Identify the exact interface specification and supported data rate.  
2. Obtain the manufacturer routing constraints.  
3. Establish impedance targets with the PCB fabricator.  
4. Calculate trace geometry using the actual stack-up.  
5. Control differential-pair spacing and skew.  
6. Define return-path continuity and reference planes.  
7. Validate via transitions and connector discontinuities.  
8. Run signal-integrity analysis where required.  

> Do not invent a universal impedance or trace width. Those values depend on the interface and manufactured stack-up.

