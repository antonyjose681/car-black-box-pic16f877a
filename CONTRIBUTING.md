# Contributing to Car Black Box (PIC16F877A)

Thank you for your interest in contributing! Because this project targets an 8-bit **PIC16F877A** microcontroller with tight hardware limits, please keep the following guidelines in mind.

## Hardware & Firmware Constraints

- **Compiler & Standard:** Microchip XC8 (`-std=c99`, `-Wall`). Keep builds warning-free.
- **SRAM Budget (368 bytes):** Avoid large stack buffers or unnecessary global arrays; prefer `const` qualifiers for lookup tables and string literals so XC8 places them in Flash.
- **Hardware Call Stack (8 levels):** Keep maximum call depth `<= 6` levels to leave headroom for XC8 helper routines or future ISRs.
- **No Floating-Point Math:** Use integer scaling and fixed-point arithmetic instead of `float`/`double`.
- **Display Width (16×2 CLCD):** Verify every `clcd_print()` string fits strictly within columns `0`–`15`.
- **Layer Separation:** Keep PIC16F877A SFR register accesses inside `src/drivers/` and EEPROM address layout inside `src/app/storage.c`.

## Development Workflow

1. Fork the repository and create a feature or bugfix branch:
   ```bash
   git checkout -b fix/your-change-summary
   ```
2. Make focused, well-commented changes following the existing header/Doxygen comment style.
3. Build cleanly using `make` or **MPLAB X IDE (`CarBlackBox.X`)** and verify behavior in **PICSimLab (PICGenios / PIC16F877A)** or on physical hardware.
4. Update `CHANGELOG.md` and relevant files in `docs/` if behavior or pin mappings change.
5. Open a Pull Request using the repository PR template.
