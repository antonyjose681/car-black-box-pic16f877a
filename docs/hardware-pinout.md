# Hardware Pinout & Peripheral Reference (PIC16F877A)

This guide documents the complete hardware pin mapping, microcontroller configuration bits, peripheral register settings, and external EEPROM layout for the **PIC16F877A (40-pin PDIP)** operating at **20 MHz**.

---

## 1. PIC16F877A Pin Assignments

| Pin (40-PDIP) | Port / Pin | Direction | Connected Peripheral | Signal / Function |
| :---: | :---: | :---: | :--- | :--- |
| 2 | `RA0 / AN0` | Input (Analog) | Speed Potentiometer | Analog speed input (`0`–`5 V` → `00`–`99`) |
| 9 | `RE1 / AN6` | Output (Digital) | 16×2 CLCD | `EN` (Enable strobe) |
| 10 | `RE2 / AN7` | Output (Digital) | 16×2 CLCD | `RS` (Register Select: `0` = Cmd, `1` = Data) |
| 13, 14 | `OSC1`, `OSC2` | Oscillator | 20 MHz Crystal | HS Oscillator + 22 pF load capacitors |
| 18 | `RC3 / SCL` | Input (MSSP) | DS1307 & AT24C02 | I2C Clock (`100 kHz`, external 4.7 kΩ pull-up) |
| 23 | `RC4 / SDA` | Input (MSSP) | DS1307 & AT24C02 | I2C Data (`100 kHz`, external 4.7 kΩ pull-up) |
| 25 | `RC6 / TX` | Output | UART / USB-TTL | Asynchronous TX (`9600 bps, 8N1`) |
| 26 | `RC7 / RX` | Input | UART / USB-TTL | Asynchronous RX (reserved) |
| 27–30 | `RD4`–`RD7` | Output | 16×2 CLCD | 4-bit Data Bus (`D4`–`D7`; `RW` tied to GND) |
| 33 | `RB0` | Input | Keypad `SW1` | Collision (`C `) / Digit `'0'` / Up / Increment |
| 34 | `RB1` | Input | Keypad `SW2` | Gear Up / Digit `'1'` / Down / Next Field |
| 35 | `RB2` | Input | Keypad `SW3` | Gear Down |
| 36 | `RB3` | Input | Keypad `SW4` | Login / Select / Save (`LVP = OFF` required) |
| 37 | `RB4` | Input | Keypad `SW5` | Back / Cancel / Exit |
| 38 | `RB5` | Input | Keypad `SW6` | Reserved (`INPUT_LINES = 0x3F`) |

> **Important:** All keypad switches (`SW1`–`SW6`) are active-low with external pull-up resistors (`ALL_RELEASED = 0x3F`). Low-Voltage Programming (`LVP`) **must** remain disabled (`#pragma config LVP = OFF`) so `RB3` operates as a standard digital input for `SW4`.

---

## 2. Configuration Bits (`src/app/main.c`)

| Bit | Setting | Rationale |
| :--- | :---: | :--- |
| `FOSC` | `HS` | 20 MHz high-speed crystal oscillator |
| `WDTE` | `OFF` | Watchdog Timer disabled |
| `PWRTE` | `ON` | 72 ms power-up stabilization timer |
| `BOREN` | `ON` | Brown-out reset protection |
| `LVP` | `OFF` | Releases `RB3/PGM` for `SW4` keypad input |
| `CPD`, `WRT`, `CP` | `OFF` | Memory code/write protection disabled for development |

---

## 3. Peripheral Timing & Register Configuration

### ADC (`src/drivers/adc.c`)
- **`ADCON1 = 0xC2`**:
  - `ADFM = 1`: Right-justified 10-bit result in `ADRESH:ADRESL`.
  - `ADCS2 = 1` + `ADCS1:0 = 10` (`ADCON0 = 0x81`): Conversion clock `Fosc / 64` → `Tad = 3.2 µs` at 20 MHz (satisfies PIC16F877A minimum `Tad >= 1.6 µs`).
  - `PCFG3:0 = 0010`: `AN0`–`AN4` analog; `RE0`–`RE2` configured as **digital I/O** to prevent Read-Modify-Write corruption on CLCD `RS`/`EN`.
- **Acquisition delay:** `20 µs` after channel selection before setting `GO = 1`.

### I2C Master (`src/drivers/i2c.c`)
- **Mode:** MSSP I2C Master (`SSPCON = 0x28`), slew rate control disabled for 100 kHz (`SSPSTAT = 0x80`).
- **Clock formula:** `SSPADD = (Fosc / (4 * Baud)) - 1 = (20,000,000 / 400,000) - 1 = 49`.
- **Bus addresses:**
  - DS1307 RTC: `0xD0` (Write) / `0xD1` (Read)
  - AT24C02 EEPROM (`A2=A1=A0=0`): `0xA0` (Write) / `0xA1` (Read)

### UART (`src/drivers/uart.c`)
- **Mode:** Asynchronous 8-bit, no parity, 1 stop bit (`8N1`), high-speed BRG (`BRGH = 1`).
- **Baud generator:** `SPBRG = (20,000,000 / (16 * 9600)) - 1 = 129` → actual `9615.4 bps` (`+0.16%` error).

---

## 4. External EEPROM (AT24C02) Memory Map

| Address Range | Size | Purpose |
| :---: | :---: | :--- |
| `0x00` – `0x63` | 100 bytes | 10-entry FIFO circular event log (`10 × 10` bytes: `HHMMSS` + `EV` + `SP`) |
| `0x64` | 1 byte | `log_write_idx` — next physical slot to write (`0`–`9`) |
| `0x65` | 1 byte | `log_count` — number of valid logs stored (`0`–`10`) |
| `0x66` | 1 byte | `EEPROM_MAGIC_VALUE` (`0xA5`) — marks EEPROM metadata initialized |
| `0x67` | 1 byte | Reserved |
| `0x68` – `0x6B` | 4 bytes | Persisted 4-digit ASCII password (defaults to `"1010"` on first boot) |
| `0x6C` – `0xFF` | 148 bytes | Unused / available for future expansion |
