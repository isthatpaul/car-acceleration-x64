## LBYARCH MCO 2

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
