# Changelog

All notable changes to this project are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [2.0.0] - 2026-12-23

### Added
- **Modular repository structure** separating `include/`, `src/app/`, `src/drivers/`, `docs/`, and `CarBlackBox.X/`.
- **Dedicated persistence manager** (`include/storage.h`, `src/app/storage.c`) implementing a true FIFO circular buffer in AT24C02 EEPROM with power-cycle persistence for logs, write indices, and user password.
- **Full PIC16F877A configuration bits** (`FOSC = HS`, `WDTE = OFF`, `PWRTE = ON`, `BOREN = ON`, `LVP = OFF`, `CPD/WRT/CP = OFF`) in `src/app/main.c`.
- **Standalone XC8 CLI `Makefile`** and valid **MPLAB X IDE project** (`CarBlackBox.X/nbproject/{project.xml,configurations.xml}`).
- **Live lockout countdown** (`Wait 30 Sec` → `Wait 01 Sec`) during brute-force lockout.
- **Cancel/Exit shortcuts (`SW5`)** on the Login and Main Menu screens.
- **Comprehensive documentation** (`README.md`, `docs/architecture.md`, `docs/hardware-pinout.md`, `CONTRIBUTING.md`, `LICENSE`).

### Fixed
- **Circular buffer wrap-around wiping logs (`dashboard.c`, `view_log.c`, `download_log.c`):** Previously, wrapping `address` to `0` after the 10th event caused `total_log = address / 10` to become `0` and display `"No Logs Found!"`. Fixed with independent `log_write_idx` and `log_count` pointers persisted in EEPROM, reading entries in exact chronological FIFO order.
- **Double keypad polling swallowing password presses (`main.c`, `dashboard.c`):** Previously, both `main()` and `login_screen()` called `read_digital_keypad(STATE)` in the same loop iteration, dropping falling-edge presses during authentication. Fixed by reading the keypad once per tick and passing `key` into `dashboard()` and `login_screen()`.
- **Re-login authentication bypass (`dashboard.c`):** `login_index` was never reset after a successful login, allowing subsequent `SW4` presses to bypass password entry. Fixed by resetting `login_index`, `login_delay`, and `attempts_left` upon login success.
- **Inverted I2C ACK/NACK bit (`i2c.c`):** `i2c_read(0)` previously set `ACKDT = 0` (sending ACK instead of NACK on single-byte reads), risking I2C bus lockups on real DS1307/AT24C02 hardware. Fixed to `ACKDT = (ack != I2C_NACK) ? 0 : 1`, added `TRISC3`/`TRISC4` input setup, true repeated start (`RSEN = 1`), and bus-idle waits after ACK and write cycles.
- **ADC/PORTE analog conflict & missing acquisition timing (`adc.c`, `main.c`):** Configured `ADCON1 = 0xC2` (right-justified, `Fosc/64` for valid `Tad = 3.2 us`, `RE0`–`RE2` set to digital I/O to avoid Read-Modify-Write corruption on CLCD `RS`/`EN`), added 20 µs acquisition delay, and initialized ADC before CLCD.
- **Initial `"ON"` event never logged (`dashboard.c`):** Added one-time startup logging so the power-on event is recorded immediately.
- **Log #10 ASCII overflow (`view_log.c`, `download_log.c`):** Fixed `'0' + 10` printing `':'` by using 0-based indices (`0`–`9`) on the 16-column CLCD and two-digit serial numbering (`01.`–`10.`) over UART.
- **EEPROM write delay optimization hazard (`external_eeprom.c`):** Replaced empty busy-wait loop (`for (wait = 3000; wait--;);`) with deterministic `__delay_ms(5)` so compiler optimizations (`-O2`) cannot break AT24C02 write cycles.
- **Password not persisted across resets (`change_password.c`, `storage.c`):** Password updates now write to AT24C02 EEPROM (`0x68`–`0x6B`) and reload automatically on boot.
- **Software debouncing (`digital_keypad.c`):** Added 20 ms switch debounce in `STATE_DETECTION` mode to prevent mechanical bounce double-triggers.
- **Floating-point bloat (`dashboard.c`):** Replaced `read_adc(0) / 10.23` with exact integer scaling `(read_adc(CHANNEL0) * 99UL) / 1023UL`.
- **RTC 24-hour & CH bit masking (`ds1307.c`, `rtc.c`):** Guaranteed 24-hour mode (`& 0x3F`) and active oscillator (`CH = 0`, `& 0x7F`), cleared CLCD before status messages, and clamped decoded fields defensively.
- **Compiler warnings & cleanup (`uart.h`, `external_eeprom.h`, `main.c`):** Fixed `const char *` signatures, cleaned leftover `XC_HEADER_TEMPLATE_H` include guards, and removed unused variables (`gear[]`, duplicate `attempts`).

## [1.0.0] - 2026-01-30

### Added
- Initial flat-directory PIC16F877A Car Black Box prototype by Allen Stanley with CLCD, ADC, keypad, DS1307 RTC, AT24C02 EEPROM, and UART drivers.
