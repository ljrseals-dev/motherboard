# Electrical Bring-up Procedure

**Document:** JOWIPHON-MB-01 / bring-up  
**Classification:** PROPOSED process · Status: NOT RUN  

## Preconditions

- Approved component list and schematics  
- Current-limited lab supply  
- Documented rail tolerances and sequencing  
- Unpowered resistance checks completed  

## Sequence

1. Confirm input polarity and protection.  
2. Apply power with current limit.  
3. Verify each rail within tolerance.  
4. Confirm sequencing and reset de-assertion.  
5. Check processor initialization indicators.  
6. Verify memory training / detection.  
7. Exercise storage and networking links.  
8. Confirm BMC out-of-band communication.  
9. Exercise sensors and fan control.  
10. Capture boot logs and any fault registers.  

Any rail or sequence failure → **stop**, record, and do not proceed.

