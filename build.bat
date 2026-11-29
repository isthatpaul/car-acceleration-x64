@echo off
setlocal
pushd "%~dp0"

rem SASM supplies NASM. Its minimal GCC bundle may contain only a linker,
rem so prefer the complete 64-bit compiler bundled with CodeBlocks.
rem Set NASM_EXE / GCC_EXE to use another installation.
if not defined NASM_EXE set "NASM_EXE=%ProgramFiles(x86)%\SASM\NASM\nasm.exe"
if not exist "%NASM_EXE%" set "NASM_EXE=nasm.exe"
if not defined GCC_EXE if exist "%ProgramFiles%\CodeBlocks\MinGW\bin\gcc.exe" set "GCC_EXE=%ProgramFiles%\CodeBlocks\MinGW\bin\gcc.exe"
if not defined GCC_EXE set "GCC_EXE=%ProgramFiles(x86)%\SASM\MinGW64\bin\gcc.exe"
if not exist "%GCC_EXE%" set "GCC_EXE=gcc.exe"

if not exist build mkdir build
if errorlevel 1 goto failed
echo Assembling NASM for Windows x64...
"%NASM_EXE%" -f win64 -g -F cv8 "acceleration.asm" -o "build\acceleration_asm.obj"
if errorlevel 1 goto failed
echo Compiling C and linking the NASM object...
"%GCC_EXE%" -m64 -std=c11 -O2 -Wall -Wextra -Werror -fno-fast-math -ffp-contract=off -fno-tree-vectorize "car-acceleration-x64\main.c" "build\acceleration_asm.obj" -o "build\car-acceleration.exe"
if errorlevel 1 goto failed
echo Built build\car-acceleration.exe
popd
exit /b 0

:failed
echo Build failed. See README.md for NASM and full 64-bit GCC setup.
popd
exit /b 1