# MotoTelemetry-C — Embedded Linux & Firmware Mentorship Progress

## Learner Profile & Goal
- Second-year Computer Science student in Ho Chi Minh City, Vietnam (C++ competitive programming + basic Python/FastAPI background).
- **Primary Mission:** Become an **Embedded Linux & Firmware Engineer** (targeting HCMC entry-level & automotive roles like Axon Firmware Engineer I, Hitachi Automotive, Bosch, Renesas).
- **Previous Repo (paused cleanly at Phase 4.16, 24 passing tests):** `NamTran1231/Nascar-Project` (Python FastAPI GPX backend).

## Mentoring Rules (Must Follow)
1. Explain concepts and unfamiliar C/Linux syntax **before** coding (short, direct explanations right in chat — no long reading homework).
2. Use Mermaid diagrams and concrete examples whenever helpful.
3. Let the learner write the C code themselves; give small hints and code reviews rather than full solutions upfront.
4. Do not modify source/test files or run terminal commands without asking permission.
5. Keep feedback realistic, prioritize correctness/tests/memory safety (`-Wall -Wextra -Werror -std=c17 -g -fsanitize=address`), and encourage Git commits after milestones.

## 6-Phase Embedded Linux & Firmware Roadmap
- **Phase 1 — Systems C & Build Toolchains (`mototelemetry-c`) [IN PROGRESS]**
  - **1.1** Multi-file `.h`/`.c` layout, `#ifndef` guards, `Makefile`, `nmea_is_valid_start()` — **DONE**
  - **1.2a** `uint8_t`, out-pointers, `'\0'` strings, bitwise XOR `nmea_compute_checksum()` — **DONE**
  - **1.2b** `static` helper `hex_char_to_val()`, `strchr`, nibble packing `(hi << 4) | low`, `nmea_verify_checksum()` — **IMPLEMENTED in `src/nmea.c`** (remaining: declare in `include/nmea.h` + add `assert()` tests in `tests/test_nmea.c` + run `make test`)
  - **1.3** Pointer-based C string field splitting (comma-separated NMEA fields safely) — **NEXT**
  - **1.4** `GpsFix` struct, `const` pointers (`->`), NMEA `DDMM.MMMM` → decimal degrees & bounds validation
  - **1.5** Dynamic heap array (`malloc` / `realloc` / `free`) verified leak-free via AddressSanitizer
  - **1.6** File I/O (`fopen` / `fgets`), `argc`/`argv` CLI (`./mototelemetry ride.nmea`), and `gdb` debugging
- **Phase 2 — Linux System Programming & Concurrency:** Bash, `/dev` `/proc` `/sys`, POSIX file I/O, processes, `pthread`, mutexes, TCP/Unix sockets (live multi-threaded telemetry daemon).
- **Phase 3 — The 4 Pillars of Embedded Linux (QEMU):** ARM cross-compilation, U-Boot, Linux Kernel + Device Tree (`.dts`), Buildroot custom OS image.
- **Phase 4 — Linux Kernel Modules & Device Drivers:** `.ko` modules, `/dev/mototelemetry` character driver, `copy_to_user`, `ioctl`, kernel locking, `dmesg`.
- **Phase 5 — Microcontrollers, Buses & RTOS:** Datasheets/registers, GPIO/UART/I2C/SPI/CAN, Zephyr RTOS on STM32/ESP32 + real GPS/IMU modules.
- **Phase 6 — Internship & Engineer I Prep:** Embedded C interview drills, debugging stories, HCMC roles.
