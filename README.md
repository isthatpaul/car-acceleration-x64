# LBYARCH MCO 2 — Car Acceleration (C & x86-64)

Computes the acceleration (m/s²) of multiple cars stored in a `Y × 3` single-precision float matrix (`Vi`, `Vf`, `T`), comparing a C reference implementation against a Windows x86-64 NASM implementation using scalar SIMD floating-point registers and instructions.

**Authors:** Paul Martin Ryan Crisologo, Jericho Ocampo

---

## How to Build and Run

1. Open a terminal in the project root directory (where `build.bat` is located).
2. Build the program:
   ```powershell
   .\build.bat
   ```
3. Run the assignment sample check:
   ```powershell
   .\build\car-acceleration.exe --sample
   ```
   Expected output:
   ```text
   Acceleration (m/s^2):
   2
   3
   5
   Correctness: PASS (C and NASM compared; expected 2, 3, 5).
   ```
4. Test with custom input:
   ```powershell
   .\build\car-acceleration.exe
   ```
5. Run the benchmark (`Y = {10, 100, 1000, 10000}`, 30 runs each):
   ```powershell
   .\build\car-acceleration.exe --benchmark
   ```

> Run the executable from the project root folder so benchmark results are saved to `results/benchmark.csv`.

---

## Build Requirements

- **OS / Architecture:** Windows x64
- **Assembler:** NASM
- **Compiler:** Complete 64-bit MinGW-w64 GCC *(SASM's minimal GCC bundle may lack the C compiler required for this project)*

`build.bat` automatically runs from its own directory, searches `PATH` and common SASM, NASM, MSYS2, and Code::Blocks locations, validates that GCC can compile and link a Windows x64 C program, and prints the selected tool paths.

If your tools are installed elsewhere, add them to `PATH` or set their paths in Command Prompt (`cmd`) before building:

```bat
set "NASM_EXE=C:\your-tools\nasm.exe"
set "GCC_EXE=C:\your-tools\mingw64\bin\gcc.exe"
build.bat
```

*(Replace the example paths with your actual tool locations. Assembler and compiler check logs are written to the gitignored `build/` folder.)*

---

## Execution Time and Performance Analysis

Each input size `Y = {10, 100, 1000, 10000}` was timed over **30 runs** (after 10 warm-ups) using `.\build\car-acceleration.exe --benchmark`. Full per-run measurements are saved in [`results/benchmark.csv`](results/benchmark.csv).

| Rows (`Y`) | C Mean (µs) | x86-64 NASM Mean (µs) | Correctness |
| ---------: | ----------: | --------------------: | :---------: |
|         10 |    0.043333 |              0.050000 |    PASS     |
|        100 |    0.346667 |              0.360000 |    PASS     |
|      1,000 |    3.333333 |              3.303333 |    PASS     |
|     10,000 |   33.236667 |             33.276667 |    PASS     |

### Analysis

- **Similar C and x86-64 speeds:** Both implementations perform almost identically (within ~1% at 1,000 and 10,000 rows, averaging ~3.3 ns per car). With optimization enabled (`-O2`) and auto-vectorization disabled, the C compiler generates nearly the same scalar SSE instructions (`movss`, `divss`, `subss`, `cvtss2si`) as `acceleration.asm`.
- **Linear scaling:** Execution time grows linearly with the number of cars — multiplying `Y` by 10 (`100 → 1,000 → 10,000`) multiplies runtime by ~10× (`0.35 µs → 3.3 µs → 33.2 µs`).
- **Small-input timing noise:** At `Y = 10`, execution finishes faster than the timer's `0.1 µs` tick resolution, causing slight variation compared to the larger sizes.
- **100% correctness:** C and x86-64 NASM produced zero mismatches across all 30 runs for every input size and matched the expected sample output (`2, 3, 5`).

---

## Program Output and Correctness Check

![Program output with correctness check](results/sample-output.png)

---

## Demo Video

- [Watch Demo Video on YouTube](https://youtu.be/NB8Ugvga-3I)
