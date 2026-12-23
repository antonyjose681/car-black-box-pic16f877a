# Firmware Architecture & Design Notes

This document describes the internal architecture, data structures, timing decisions, and resource constraints of the PIC16F877A Car Black Box firmware.

---

## 1. Layered Software Architecture

The firmware is separated into three clear layers so hardware registers remain isolated from UI and business logic:

```text
+----------------------------------------------------------------------+
|                        Application / UI Layer                        |
|  main.c | dashboard.c | menu_screen.c | view_log.c | download_log.c  |
|  rtc.c  | change_password.c                                          |
+----------------------------------------------------------------------+
                                   |
+----------------------------------------------------------------------+
|                      Persistence / Storage Layer                     |
|                              storage.c                               |
|        (FIFO Ring Buffer, Boot Magic Check, Password Storage)        |
+----------------------------------------------------------------------+
                                   |
+----------------------------------------------------------------------+
|                     PIC16F877A Peripheral Drivers                    |
|   adc.c | clcd.c | digital_keypad.c | i2c.c | ds1307.c | uart.c |    |
|                          external_eeprom.c                           |
+----------------------------------------------------------------------+
```

### Key Architectural Guarantees

- **Single-source keypad polling:** `read_digital_keypad(STATE)` is called exactly once per state-machine tick in `STATE_DASHBOARD` and `STATE_LOGIN`, preventing falling-edge keypresses from being silently consumed by nested callers.
- **Zero cross-module raw globals for EEPROM:** All EEPROM address arithmetic and ring-buffer state live inside `src/app/storage.c` behind the `include/storage.h` API (`EventLog` struct).
- **Deterministic initialization order:** `init_adc()` runs **before** `init_clcd()` in `main.c` so `ADCON1` switches `PORTE` (`RE1`/`RE2`) from default analog mode to digital mode before the CLCD driver toggles `RS` and `EN`.

---

## 2. FIFO Circular Event Buffer (`storage.c`)

External EEPROM (`AT24C02`, 256 bytes) stores up to `MAX_LOGS = 10` records (`LOG_ENTRY_SIZE = 10` bytes each) from `0x00` to `0x63`, along with 3 metadata bytes (`0x64`–`0x66`) and the 4-byte system password (`0x68`–`0x6B`).

### Record Format (10 Bytes)

| Offset | Field | Length | Example (ASCII) |
| :---: | :--- | :---: | :--- |
| `0..5` | Timestamp (`HHMMSS`, colons omitted) | 6 bytes | `'1','4','2','5','0','8'` |
| `6..7` | Event Signature | 2 bytes | `'G','3'` or `'C',' '` |
| `8..9` | Vehicle Speed (`00`–`99`) | 2 bytes | `'6','4'` |

### Ring Buffer Math

Two persisted unsigned 8-bit indices track buffer state:

- `log_write_idx` (`0..9`): Physical slot for the next event write.
- `log_count` (`0..10`): Total valid records currently stored.

**On Write (`storage_store_event`):**
1. Write 10 bytes to `EEPROM_LOG_BASE_ADDR + (log_write_idx * 10)`.
2. `log_write_idx = (log_write_idx + 1) % 10`.
3. `if (log_count < 10) log_count++`.
4. Persist `log_write_idx` and `log_count` to EEPROM.

**On Chronological Read (`storage_read_event(i)` for `0 <= i < log_count`):**
- `oldest_slot = (log_count < 10) ? 0 : log_write_idx`
- `physical_slot = (oldest_slot + i) % 10`
- `eeprom_addr = physical_slot * 10`

This guarantees that `i = 0` is always the oldest retained record and `i = log_count - 1` is always the newest record—even after wrapping past 10 events—while surviving power cycles.

### First-Boot Recovery

Address `0x66` holds `EEPROM_MAGIC_VALUE` (`0xA5`). On a brand-new or erased EEPROM (`0xFF`), `storage_init()` writes `log_write_idx = 0`, `log_count = 0`, and `DEFAULT_PASSWORD = "1010"`, and commits `0xA5` **last**. If power fails mid-initialization, the next reset safely re-runs initialization.

---

## 3. PIC16F877A Resource Budget

The PIC16F877A provides **8K words Flash**, **368 bytes SRAM**, and an **8-level hardware call stack**.

### Worst-Case Call Stack Depth

| Call Path | Depth |
| :--- | :---: |
| `main` → `view_log` → `storage_read_event` → `read_external_eeprom` → `i2c_read` → `i2c_wait_for_idle` | **5** |
| `main` → `dashboard` → `storage_store_event` → `write_external_eeprom` → `i2c_write` → `i2c_wait_for_idle` | **5** |
| `main` → `dashboard` → `display_time` → `clcd_print` → `clcd_write` | **4** |

Maximum runtime stack depth is **5 of 8 hardware levels** (3 levels of margin, no interrupts enabled).

### Integer-Only Arithmetic

Speed conversion uses pure 32-bit/16-bit integer math:

```c
speed_val = (unsigned int)(((unsigned long)read_adc(CHANNEL0) * 99UL) / 1023UL);
```

This eliminates the XC8 software floating-point library, saving Flash and SRAM while mapping `0..1023` accurately onto `0..99`.

---

## 4. Note on Reference PDF vs. Target Hardware

The included reference specification (`docs/car-black-box.pdf`) describes a conceptual Emertxe **CAN Black Box** architecture using a PIC18F4580 and MCP2551 CAN transceiver. This repository implements the **PIC16F877A / PICGenios** standalone variant where vehicle events are simulated via the on-board digital keypad (`SW1`–`SW6`) and analog potentiometer (`AN0`), and log export is performed over 9600-baud UART.
