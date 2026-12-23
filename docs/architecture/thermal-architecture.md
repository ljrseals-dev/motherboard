# Thermal Architecture — Proposed

**Document:** JOWIPHON-MB-01 / thermal  
**Classification:** PROPOSED  

## First-order model

Heat dissipation:

\[
P_{\text{heat}} = P_{\text{input}} - P_{\text{useful output}}
\]

Junction temperature estimate:

\[
T_j = T_a + P_{\text{heat}} \, R_{\theta}
\]

Where:

- \(T_j\): estimated component junction temperature  
- \(T_a\): ambient temperature  
- \(P_{\text{heat}}\): dissipated power  
- \(R_{\theta}\): applicable thermal resistance  

## Required outputs

- [ ] Thermal load table (per major component)  
- [ ] Heatsink and fan specifications  
- [ ] Airflow direction diagram  
- [ ] Thermal simulation assumptions  
- [ ] Temperature sensor locations  
- [ ] Measured thermal validation report  

## Status

All numerical thermal budgets remain **NOT RUN**. Concept illustration: `docs/images/power-thermal-concept.jpg`.

