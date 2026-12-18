# FAIT LINUX roadmap

## Foundation
- [x] Repository initialized
- [x] Freestanding x86_64 entry stub
- [x] Linker layout and CMake build definition
- [x] Early COM1 serial diagnostics
- [ ] Validate toolchain build in CI
- [ ] Boot under QEMU with Limine

## Kernel
- [ ] GDT and IDT
- [ ] CPU exception handlers
- [ ] Physical memory manager
- [ ] Virtual memory manager
- [ ] Timer and interrupt controller
- [ ] Scheduler and process model
- [ ] System call interface

## System
- [ ] Storage and filesystem layer
- [ ] Device driver framework
- [ ] Userspace loader and init
- [ ] Networking
- [ ] User and permission model

## Product
- [ ] FAIT Desktop
- [ ] Core applications
- [ ] FAIT PKG package manager
- [ ] Installer and verified updater
- [ ] Reproducible release ISO

A checked item means source has been added to this repository; it does not imply hardware validation unless explicitly stated.
