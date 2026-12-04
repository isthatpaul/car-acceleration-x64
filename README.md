## LBYARCH MCO 2

**Authors:** Paul Martin Ryan Crisologo, Jericho Ocampo

1. Go to dir where build.bat is

2. Run: `.\build.bat`

3. Check assignment's sample: `.\build\car-acceleration.exe --sample`

   Expected:

   ```text
   Acceleration (m/s^2):
   2
   3
   5
   Correctness: PASS (C and NASM compared; expected 2, 3, 5).
   ```

4. Test own input: `.\build\car-acceleration.exe`

5. Run the required benchmarks: `.\build\car-acceleration.exe --benchmark`

### Build requirements

Use Windows x64 with **NASM** and a **complete MinGW-w64 GCC compiler**. SASM's minimal GCC bundle may not contain the C compiler needed for this project.

The project can be saved in any folder. `build.bat` automatically uses its own folder, searches PATH and common SASM, NASM, MSYS2 and CodeBlocks locations, and checks that GCC can compile and link a Windows x64 C program. It prints the tool paths it selects.

If the tools are installed elsewhere, add their folders to PATH or set their full executable paths in CMD before running the script:

```bat
set "NASM_EXE=C:\your-tools\nasm.exe"
set "GCC_EXE=C:\your-tools\mingw64\bin\gcc.exe"
build.bat
```

Replace the example paths with the actual locations on your computer. Compiler and assembler check logs are written under the ignored `build/` folder. Run the executable from the project folder so benchmark output is saved under `results/`.

### Execution Time and Performance Analysis

Each input size `Y = {10, 100, 1000, 10000}` was timed over **30 runs** (after 10 warm-ups) using `.\build\car-acceleration.exe --benchmark`. Full per-run measurements are saved in `results/benchmark.csv`.

| Rows (`Y`) | C Mean (µs) | x86-64 NASM Mean (µs) | Correctness |
| ---------- | ----------- | --------------------- | ----------- |
| 10         | 0.043333    | 0.050000              | PASS        |
| 100        | 0.346667    | 0.360000              | PASS        |
| 1,000      | 3.333333    | 3.303333              | PASS        |
| 10,000     | 33.236667   | 33.276667             | PASS        |

#### Performance Analysis

- **Similar C and x86-64 speeds:** Both implementations perform almost identically (within ~1% at 1,000 and 10,000 rows, averaging ~3.3 ns per car). With optimization enabled (`-O2`) and auto-vectorization disabled, the C compiler generates nearly the same scalar SSE instructions (`movss`, `divss`, `subss`, `cvtss2si`) as `acceleration.asm`.
- **Linear scaling:** Execution time grows linearly with the number of cars — multiplying `Y` by 10 (`100 → 1,000 → 10,000`) multiplies runtime by ~10× (`0.35 µs → 3.3 µs → 33.2 µs`).
- **Small-input timing noise:** At `Y = 10`, execution finishes faster than the timer's `0.1 µs` tick resolution, causing slight variation compared to the larger sizes.
- **100% correctness:** C and x86-64 NASM produced zero mismatches across all 30 runs for every input size and matched the expected sample output (`2, 3, 5`).

### Program Output and Correctness Check

![Program output with correctness check](results/sample-output.png)

### Demo Video

- [Watch Demo Video on YouTube](https://youtu.be/NB8Ugvga-3I)
