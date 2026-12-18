# FAIT LINUX
**INDEPENDENT BY DESIGN** — **BUILT FROM THE GROUND UP**

FAIT LINUX is an independent operating-system project. It is not a Debian, Ubuntu, or other Linux distribution derivative.

## Current foundation
- Target: x86_64
- Boot interface: Limine-compatible ELF entry point
- Kernel language: C with a small x86_64 assembly entry stub
- Build system: CMake and Clang/LLVM
- Initial output: freestanding ELF kernel
- Memory groundwork: bitmap-based physical-frame allocator module

The frame allocator is an early reusable memory-management component. It accepts a caller-provided bitmap and aligned physical-memory range. Bootloader memory-map parsing, reserved-region handling, and integration into kernel startup are not implemented yet.

This repository is an early operating-system foundation, not a finished OS. Interrupt handling, virtual memory, scheduling, userspace, drivers, filesystem, desktop, installer, and package manager remain under development.

## Build
Requirements: CMake, Ninja or Make, Clang/LLVM, and LLD.

```sh
cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_ASM_COMPILER=clang
cmake --build build
ctest --test-dir build --output-on-failure
```

The kernel output is `build/FAIT-LINUX.elf`. The unit-test executable checks the frame allocator. A complete bootable ISO is not produced yet.

## Roadmap
1. Boot foundation and serial diagnostics
2. CPU exceptions and interrupt handling
3. Physical and virtual memory management
4. Processes and scheduler
5. Filesystem and storage drivers
6. System calls and userspace
7. FAIT Desktop and core applications
8. Networking, security, installer, and package manager
9. Automated QEMU testing and release images

## Project identity
- Name: FAIT LINUX
- Motto: INDEPENDENT BY DESIGN
- Architecture: x86_64 first; ARM64 and RISC-V are future goals
- Visual identity: deep purple, black, and silver

Contributions and technical review are welcome.
