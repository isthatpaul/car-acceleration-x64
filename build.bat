@echo off
setlocal
pushd "%~dp0" || exit /b 1

if not exist build mkdir build
if not exist "build\" goto failed
set "NASM_TOOL="
set "GCC_TOOL="
set "CFLAGS=-m64 -std=c11 -O2 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off -fno-tree-vectorize"

rem Prefer tools on PATH, then check common Windows installations.
rem Explicit NASM_EXE / GCC_EXE paths take priority and are validated too.
echo Finding NASM and assembling for Windows x64...
if defined NASM_EXE (
    call :try_nasm "%NASM_EXE%"
) else (
    for /f "delims=" %%T in ('where nasm.exe 2^>nul') do call :try_nasm "%%T"
    call :try_nasm "%ProgramFiles(x86)%\SASM\NASM\nasm.exe"
    call :try_nasm "%ProgramFiles%\SASM\NASM\nasm.exe"
    call :try_nasm "%ProgramFiles%\NASM\nasm.exe"
    call :try_nasm "%ProgramFiles(x86)%\NASM\nasm.exe"
)
if not defined NASM_TOOL (
    echo Error: could not find a NASM installation that assembles this source.
    echo Add NASM to PATH or set NASM_EXE to its full executable path.
    echo See build\nasm-check.log if an assembler was found.
    goto failed
)
echo Using NASM: "%NASM_TOOL%"

rem Check the compiler, Windows headers, SSE support and linker together.
> "build\gcc-check.c" echo #ifndef _WIN64
>> "build\gcc-check.c" echo #error Windows x64 is required.
>> "build\gcc-check.c" echo #endif
>> "build\gcc-check.c" echo #include ^<windows.h^>
>> "build\gcc-check.c" echo #include ^<xmmintrin.h^>
>> "build\gcc-check.c" echo int main^(void^) { LARGE_INTEGER t; QueryPerformanceCounter^(^&t^); return _mm_cvtss_si32^(_mm_set_ss^(0.0f^)^); }
echo Finding a complete Windows x64 GCC compiler...
if defined GCC_EXE (
    call :try_gcc "%GCC_EXE%"
) else (
    for /f "delims=" %%T in ('where gcc.exe 2^>nul') do call :try_gcc "%%T"
    for /f "delims=" %%T in ('where x86_64-w64-mingw32-gcc.exe 2^>nul') do call :try_gcc "%%T"
    call :try_gcc "%SystemDrive%\msys64\ucrt64\bin\gcc.exe"
    call :try_gcc "%SystemDrive%\msys64\mingw64\bin\gcc.exe"
    call :try_gcc "%ProgramFiles%\CodeBlocks\MinGW\bin\gcc.exe"
    call :try_gcc "%ProgramFiles(x86)%\CodeBlocks\MinGW\bin\gcc.exe"
    call :try_gcc "%SystemDrive%\mingw64\bin\gcc.exe"
    call :try_gcc "%SystemDrive%\MinGW\bin\gcc.exe"
    call :try_gcc "%ProgramFiles(x86)%\SASM\MinGW64\bin\gcc.exe"
    call :try_gcc "%ProgramFiles%\SASM\MinGW64\bin\gcc.exe"
)
if not defined GCC_TOOL (
    echo Error: could not find a complete GCC compiler that builds Windows x64 C programs.
    echo Add a full MinGW-w64 compiler to PATH or set GCC_EXE to its full path.
    echo SASM's minimal GCC bundle may lack the C compiler or Windows headers.
    echo See build\gcc-check.log for the last compiler check.
    goto failed
)
echo Using GCC: "%GCC_TOOL%"
echo Compiling C and linking with the NASM object...
"%GCC_TOOL%" %CFLAGS% "car-acceleration-x64\main.c" "build\acceleration_asm.obj" -o "build\car-acceleration.exe"
if errorlevel 1 goto failed
echo Built build\car-acceleration.exe
popd
exit /b 0

:failed
echo Build failed. See README.md for setup instructions.
popd
exit /b 1

:try_nasm
if defined NASM_TOOL exit /b 0
if not exist "%~1" exit /b 0
"%~1" -f win64 -g -F cv8 "acceleration.asm" -o "build\acceleration_asm.obj" > "build\nasm-check.log" 2>&1
if not errorlevel 1 set "NASM_TOOL=%~1"
exit /b 0

:try_gcc
if defined GCC_TOOL exit /b 0
if not exist "%~1" exit /b 0
"%~1" %CFLAGS% "build\gcc-check.c" -o "build\gcc-check.exe" > "build\gcc-check.log" 2>&1
if not errorlevel 1 set "GCC_TOOL=%~1"
exit /b 0
