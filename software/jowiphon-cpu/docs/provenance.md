# Provenance — Jowiphon CPU

| Artifact | Origin |
|----------|--------|
| Memory map 0x0000 / 0x1000 / 0x2000 | Documented interface of [itsjslee/sky130-math-core](https://github.com/itsjslee/sky130-math-core) `math_soc` simulation prototype |
| Math cmd encoding (cmd in [19:16], din [15:0]) | Same public README |
| CORDIC latency ~17 cycles, ALU ~2 | Same public timing description |
| Step/fault/halt execution style | Conceptual parallel to [ljrseals-dev/CPU](https://github.com/ljrseals-dev/CPU) Neuro-Silica |
| All C++ sources in this directory | Original Jowiphon implementation |

**Not included:** Verilog RTL, GDS, LibreLane scripts, or Neuro-Silica source files.
