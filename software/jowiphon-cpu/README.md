# Jowiphon CPU — RV32I Teaching Core + SKY130 Math Accelerator (Host Simulation)

**Status:** Research / teaching **software simulation** — **not** silicon, **not** a complete ISA emulator.  
**Inspiration sources (not a fork of either):**

| Source | What we take | What we do **not** claim |
|--------|----------------|---------------------------|
| [itsjslee/sky130-math-core](https://github.com/itsjslee/sky130-math-core) | RV32I-style unpipelined teaching SoC memory map; 32-bit ALU ops; 16-bit fixed-point CORDIC sin/cos; memory-mapped command interface at `0x2000` | SKY130 tapeout, GDS, LibreLane runs, or their Verilog netlist |
| [ljrseals-dev/CPU](https://github.com/ljrseals-dev/CPU) (Neuro-Silica) | Step-based execution, fixed guest RAM, explicit fault categories, host-yield style halt | Complete AArch64, MEMT1 equivalence, WASM production runtime |

## Architecture

```text
┌─────────────────────────────────────────────────────────┐
│  RV32I-lite core (unpipelined, C++23 host sim)          │
│  · 32 × x registers (x0 hardwired 0)                    │
│  · PC, cycle counter                                    │
│  · Subset: LUI, AUIPC, JAL, JALR, BEQ/BNE,              │
│            LW/SW, ADDI, ADD/SUB, AND/OR/XOR,            │
│            SLT/SLTU, SLL/SRL/SRA, EBREAK                │
└───────────────┬─────────────────────────────────────────┘
                │ load/store
┌───────────────▼─────────────────────────────────────────┐
│  Address map (sky130-math-core style)                   │
│  0x0000–0x00FF  Program RAM (64 × 32-bit words)         │
│  0x1000–0x10FF  Data RAM    (64 × 32-bit words)         │
│  0x2000         Math cmd port  (store = issue)          │
│  0x2000         Status         (load  = {valid,busy})   │
│  0x2004 / 0x2008 Result lo / hi                         │
└───────────────┬─────────────────────────────────────────┘
                │
┌───────────────▼─────────────────────────────────────────┐
│  Math core (software model of sky130 math_core)         │
│  · ALU: ADD,SUB, shifts, compares, bitwise              │
│  · CORDIC: 16-iteration fixed-point sin/cos             │
│  · Commands 0–9 matching published interface semantics  │
└─────────────────────────────────────────────────────────┘
```

## Explicit limitations

- **No physical layout**, no SKY130 PDK flow, no claim of DRC/LVS parity with itsjslee’s GDS.
- **Not** a full RV32I or AArch64 implementation.
- CORDIC is a **software** 16-iteration model for teaching; not bit-identical to their gate netlist.
- Suitable for agentic-OS host demos and unit tests only.

## Build & test

```bash
cd software/jowiphon-cpu
cmake -S . -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build --output-on-failure
./build/jowcpu_demo
```

## License / attribution

Original C++ simulation code in this tree is written for the Jowiphon project.  
Architectural **ideas** and **memory-map conventions** are documented as derived from the public READMEs of the projects named above. Do not treat this as a redistribution of their RTL or GDS.
