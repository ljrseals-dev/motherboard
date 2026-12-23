# Performance and Thermal Tuning

**Document:** JOWIPHON-MB-01 / tuning  
**Classification:** PROPOSED process · Status: NOT RUN  

Tuning is permitted **only** after the board passes electrical bring-up.

| Tuning area | Measurements | Constraints |
|---|---|---|
| CPU | Frequency, voltage, power, temperature | Manufacturer limits |
| Memory | Frequency, timing, error rate | Validated memory support |
| Cooling | Fan speed, airflow, temperature | Thermal and acoustic limits |
| Power | Efficiency, transient response | Regulator limits |
| Networking | Throughput, latency, errors | Interface specification |
| Storage | Throughput, latency, error rate | Device and interface limits |

## Tuning sequence

1. Establish a stock-configuration baseline.  
2. Record ambient temperature and input power.  
3. Measure idle and loaded behavior.  
4. Change one variable at a time.  
5. Repeat identical workloads (including LLVM compile / agent workloads).  
6. Check for errors, instability, and thermal throttling.  
7. Revert changes that violate manufacturer limits.  
8. Publish the final settings and measured results.  

> No overclock or voltage modification is accepted without documented stability and thermal testing.

