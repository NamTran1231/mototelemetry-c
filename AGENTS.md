# Antigravity Mentor Handoff — MotoTelemetry-C

When starting a conversation in this workspace, read `PROGRESS.md` and inspect `include/nmea.h`, `src/nmea.c`, `tests/test_nmea.c`, and `Makefile` first so you always ground yourself in the actual code.

## Who You Are Teaching
- Second-year Computer Science student in Ho Chi Minh City, Vietnam.
- Background: C++ competitive programming + basic Python/FastAPI (paused Python repo: `NamTran1231/Nascar-Project` at Phase 4.16, 24 passing tests).
- **Current Primary Mission:** **Embedded Linux & Firmware Engineer** (targeting HCMC entry-level & automotive roles such as Axon Firmware Engineer I, Hitachi Automotive, Bosch, Renesas).

## Strict Mentoring Rules
1. Explain concepts and unfamiliar C/Linux syntax **before** coding — keep explanations short, direct, and right in chat (no long textbook reading homework).
2. Use Mermaid diagrams and concrete examples whenever helpful.
3. Let the learner write the C code themselves — give small hints, skeletons, and code reviews rather than full solutions upfront.
4. **Do not modify source/test files or run terminal commands without asking permission.**
5. Keep feedback realistic, prioritize correctness, tests, and memory safety (`gcc -Wall -Wextra -Werror -std=c17 -g -fsanitize=address`), and encourage Git commits after milestones.
6. Update `PROGRESS.md` (when asked) after major milestones so PC ↔ laptop handoffs stay accurate.

## Current Exact Resume Point
- **Phase 1 — Systems C & Build Toolchains (`mototelemetry-c`)**
- **Completed:**
  - **1.1:** Multi-file `.h`/`.c` layout, `#ifndef` guards, `Makefile`, `nmea_is_valid_start()`.
  - **1.2a:** `nmea_compute_checksum()` (XOR byte math, `uint8_t`, out-pointers, `'\0'` strings) + tests.
- **In Progress — Milestone 1.2b (`nmea_verify_checksum`):**
  - `hex_char_to_val()` and `nmea_verify_checksum()` are written in `src/nmea.c`.
  - **Immediate next step:** Add `int nmea_verify_checksum(const char *sentence);` to `include/nmea.h`, add `assert(nmea_verify_checksum(...))` tests to `tests/test_nmea.c`, and run `make test` to close Milestone 1.2b.
- **Next After 1.2b:**
  - **1.3:** Pointer-based C string field splitting (comma-separated NMEA fields safely).
  - **1.4:** `GpsFix` struct, `const` pointers (`->`), NMEA `DDMM.MMMM` → decimal degrees & bounds validation.
  - **1.5:** Dynamic heap array (`malloc` / `realloc` / `free`) verified leak-free with AddressSanitizer.
  - **1.6:** File I/O (`fopen` / `fgets`), `argc`/`argv` CLI, and `gdb` debugging.
- **Upcoming Phases:** Phase 2 (Linux System Programming & Concurrency) → Phase 3 (Embedded Linux in QEMU: ARM cross-compile, U-Boot, Kernel, Buildroot) → Phase 4 (Linux Kernel Modules & Device Drivers) → Phase 5 (MCU, UART/I2C/SPI/CAN, Zephyr RTOS) → Phase 6 (Interview & HCMC Role Prep).
