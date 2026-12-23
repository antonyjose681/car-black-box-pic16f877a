# Car Black Box — PIC16F877A Event Data Recorder

![MCU](https://img.shields.io/badge/MCU-PIC16F877A-blue)
![Compiler](https://img.shields.io/badge/Compiler-Microchip%20XC8-orange)
![Language](https://img.shields.io/badge/Language-Embedded%20C%20(C99)-informational)
![License](https://img.shields.io/badge/License-MIT-green)

An embedded **Car Black Box (Event Data Recorder)** firmware engineered for the **Microchip PIC16F877A** microcontroller (20 MHz). The system continuously monitors vehicle speed, gear transitions, and collision events in real time, timestamps every event using a **DS1307 I2C RTC**, persists logs in a **10-entry FIFO circular buffer** inside an **AT24C02 external I2C EEPROM**, and provides a **password-protected 16×2 CLCD menu** with **UART log export** to a host PC.

---

## Features

- **Real-Time Dashboard:** Continuously displays current RTC time (`HH:MM:SS`), latest event (`ON`, `GN`, `G1`–`G4`, `GR`, `C `), and vehicle speed (`00`–`99`) scaled from a 10-bit ADC potentiometer using exact integer arithmetic.
- **Persistent Circular Event Logging:** Captures power-on (`ON`), gear shifts, and collision (`C `) events into an external AT24C02 EEPROM ring buffer (last 10 events in chronological FIFO order), retaining both logs and metadata across power cycles.
- **Password Authentication & Brute-Force Lockout:** 4-digit binary keypad login (`SW1` = `0`, `SW2` = `1`, default `1010`) with masked `*` feedback, blinking cursor, 3-attempt limit, and a live 30-second countdown lockout.
- **Persistent Password Management:** Two-step password confirmation flow that persists updated credentials to external EEPROM.
- **Interactive On-Device Log Viewer & Clear:** Scroll chronologically through stored events (`0`–`9`) on the 16×2 CLCD or clear all logs.
- **Serial Log Export (UART):** Streams a formatted ASCII log table over 9600 bps 8N1 UART to a PC serial terminal (CuteCom, PuTTY, Tera Term, or PICSimLab Serial Terminal).
- **Live RTC Time Configuration:** Set hours, minutes, and seconds (24-hour BCD format) directly on the DS1307 RTC via keypad with active-field blinking.

---

## System Architecture

```mermaid
flowchart LR
    subgraph Inputs["Vehicle & User Inputs"]
        POT["Speed Potentiometer<br/>(AN0 / RA0)"]
        KP["6-Key Digital Keypad<br/>(SW1-SW6 on RB0-RB5)"]
    end

    MCU["PIC16F877A<br/>20 MHz HS Crystal"]

    subgraph Peripherals["Display, Storage & Telemetry"]
        LCD["16x2 CLCD (HD44780)<br/>4-bit: RD4-RD7, RS=RE2, EN=RE1"]
        RTC["DS1307 RTC<br/>I2C 100 kHz (0xD0/0xD1)"]
        EEP["AT24C02 EEPROM<br/>I2C 100 kHz (0xA0/0xA1)"]
        PC["PC Serial Terminal<br/>UART 9600 8N1 (TX=RC6)"]
    end

    POT -- "10-bit ADC" --> MCU
    KP -- "GPIO (Active Low)" --> MCU
    MCU -- "4-bit Parallel" --> LCD
    MCU <-- "I2C Bus (RC3/RC4)" --> RTC
    MCU <-- "I2C Bus (RC3/RC4)" --> EEP
    MCU -- "UART TX" --> PC
```

### Firmware State Machine

```mermaid
stateDiagram-v2
    [*] --> Dashboard : Power-On Init & Log "ON"
    Dashboard --> Dashboard : SW1 Collision / SW2 Gear Up / SW3 Gear Down
    Dashboard --> Login : SW4 Pressed
    Login --> Dashboard : SW5 Cancel
    Login --> Lockout : 3 Failed Attempts
    Lockout --> Login : 30s Countdown Complete
    Login --> Menu : Password Verified
    Menu --> ViewLog : Select "View Log"
    Menu --> ClearLog : Select "Clear Log"
    Menu --> DownloadLog : Select "Download Log"
    Menu --> SetTime : Select "Set Time"
    Menu --> ChangePwd : Select "Change Pwd"
    Menu --> Dashboard : Select "Exit" or SW5
    ViewLog --> Menu : SW5 Back
    ClearLog --> Menu : Auto Return
    DownloadLog --> Menu : Transfer Complete
    SetTime --> Menu : SW4 Save / SW5 Cancel
    ChangePwd --> Menu : Saved / SW5 Cancel
```

---

## Project Structure

```text
.
├── CarBlackBox.X/                 # MPLAB X IDE project (PIC16F877A + XC8)
│   ├── Makefile
│   └── nbproject/
│       ├── configurations.xml
│       └── project.xml
├── include/                       # Public module headers & hardware config
│   ├── config.h                   # Oscillator, bus rates, EEPROM memory map
│   ├── main.h                     # System states, menu enums, app prototypes
│   ├── storage.h                  # FIFO log & password storage manager API
│   ├── adc.h                      # 10-bit ADC driver
│   ├── clcd.h                     # 4-bit HD44780 16x2 CLCD driver
│   ├── digital_keypad.h           # Debounced 6-switch keypad driver
│   ├── ds1307.h                   # DS1307 RTC driver
│   ├── external_eeprom.h          # AT24C02 I2C EEPROM driver
│   ├── i2c.h                      # MSSP I2C Master driver
│   └── uart.h                     # AUSART 9600-baud TX driver
├── src/
│   ├── app/                       # Application logic & UI state machine
│   │   ├── main.c                 # Config bits, init sequence, main state loop
│   │   ├── dashboard.c            # Live telemetry, event capture & login screen
│   │   ├── menu_screen.c          # Scrollable 6-item CLCD menu
│   │   ├── view_log.c             # Chronological log viewer & clear_log()
│   │   ├── download_log.c         # UART serial log exporter
│   │   ├── rtc.c                  # Interactive HH:MM:SS RTC configuration
│   │   ├── change_password.c      # Two-step password update UI
│   │   └── storage.c              # Persistent circular buffer & credential store
│   └── drivers/                   # Low-level PIC16F877A peripheral drivers
│       ├── adc.c
│       ├── clcd.c
│       ├── digital_keypad.c
│       ├── ds1307.c
│       ├── external_eeprom.c
│       ├── i2c.c
│       └── uart.c
├── docs/
│   ├── architecture.md            # Software architecture, ring buffer & resource budget
│   ├── hardware-pinout.md         # Full PIC16F877A pinout, registers & EEPROM map
│   └── car-black-box.pdf          # Original Emertxe Requirements & Design reference
├── Makefile                       # Standalone Microchip XC8 CLI Makefile
├── CHANGELOG.md                   # Detailed bug-fix and release history
├── CONTRIBUTING.md                # Embedded C guidelines & PR workflow
└── LICENSE                        # MIT License
```

---

## Hardware Pinout Summary

Compatible with the **PICGenios (PIC16F877A)** development board and **PICSimLab** simulator. See [docs/hardware-pinout.md](docs/hardware-pinout.md) for register settings and electrical details.

| Peripheral | PIC16F877A Pins | Interface / Mode |
| :--- | :--- | :--- |
| **16×2 CLCD** | `RD4`–`RD7` (Data), `RE2` (`RS`), `RE1` (`EN`) | 4-bit parallel (`RW` tied low) |
| **Digital Keypad** | `RB0` (`SW1`) – `RB5` (`SW6`) | Active-low GPIO with pull-ups (`LVP = OFF`) |
| **Speed Sensor** | `RA0` (`AN0`) | 10-bit ADC (`0`–`5 V` mapped to `00`–`99`) |
| **DS1307 RTC** | `RC3` (`SCL`), `RC4` (`SDA`) | I2C Master 100 kHz (`0xD0` / `0xD1`) |
| **AT24C02 EEPROM** | `RC3` (`SCL`), `RC4` (`SDA`) | I2C Master 100 kHz (`0xA0` / `0xA1`) |
| **UART Telemetry** | `RC6` (`TX`), `RC7` (`RX`) | Asynchronous 9600 bps, 8N1 |

---

## Keypad Controls

| Switch | Dashboard | Login Screen | Main Menu | View Log | Set Time | Change Password |
| :---: | :--- | :--- | :--- | :--- | :--- | :--- |
| **SW1** | Trigger Collision (`C `) | Enter `'0'` | Scroll Up | Previous Log | Increment Field | Enter `'0'` |
| **SW2** | Shift Gear Up | Enter `'1'` | Scroll Down | Next Log | Switch `HH→MM→SS` | Enter `'1'` |
| **SW3** | Shift Gear Down | — | — | — | — | — |
| **SW4** | Open Login Screen | — | Select Option | — | Save Time | Cancel to Menu |
| **SW5** | — | Cancel to Dashboard | Exit to Dashboard | Back to Menu | Cancel to Menu | Cancel to Menu |

> **Default Password:** `1010` (`SW2`, `SW1`, `SW2`, `SW1`). Password changes are saved to external EEPROM (`0x68`–`0x6B`) and persist across resets.

---

## Building the Firmware

### Prerequisites

- **Microchip XC8 Compiler** (v2.30+ recommended)
- **MPLAB X IDE** (v5.40+ / v6.x) *or* **GNU Make** for command-line builds
- *(Optional)* **PICSimLab** (with `PICGenios` board selected) + a serial terminal for simulation

### Option 1: MPLAB X IDE

1. Launch **MPLAB X IDE**.
2. Go to **File → Open Project...** and select the `CarBlackBox.X` directory.
3. Confirm the toolchain is set to **XC8** and target device is **PIC16F877A** in *Project Properties*.
4. Click **Build Main Project** (`F11`) to generate the `.hex` image under `CarBlackBox.X/dist/default/production/`.

### Option 2: Standalone Command-Line Build (`make`)

Ensure `xc8-cc` is in your `PATH` (or pass `XC8=/path/to/xc8-cc`):

```bash
# Build Intel HEX image (build/car_black_box.hex)
make

# View build configuration
make info

# Remove build artifacts
make clean
```

### Simulating in PICSimLab

1. Open **PICSimLab** and select **Board → PICGenios** and **Microcontroller → PIC16F877A** (`20 MHz` clock).
2. Load the compiled `.hex` file via **File → Load Hex**.
3. Adjust potentiometer **P1 (`AN0`)** to vary simulated vehicle speed (`00`–`99`).
4. Press `RB0`–`RB4` (`SW1`–`SW5`) to log gears/collisions, authenticate, and navigate menus.
5. Attach a virtual serial port (e.g., `com0com` on Windows or `socat` on Linux) at **9600 bps, 8N1** to capture **Download Log** output.

---

## Sample Output

### 16×2 CLCD Dashboard

```text
+----------------+
| TIME     EV  SP|
|14:25:08 G3  64 |
+----------------+
```

### UART Serial Log Export (`Download Log`)

```text
----------- DATA LOG -----------
NO.  TIME      EVENT  SPEED
--------------------------------
01.  14:20:01  ON     00
02.  14:20:15  GN     00
03.  14:20:22  G1     18
04.  14:21:04  G2     36
05.  14:22:19  G3     58
06.  14:23:45  C      72
--------------------------------
```

---

## Documentation

- [Architecture & Design Notes](docs/architecture.md) — Layered firmware design, FIFO ring-buffer math, and PIC16F877A resource budget.
- [Hardware Pinout & Register Map](docs/hardware-pinout.md) — Complete pin mapping, pragma configuration bits, peripheral formulas, and AT24C02 EEPROM layout.
- [Original Requirements Specification (PDF)](docs/car-black-box.pdf) — Emertxe Requirements & Design reference document.
- [Changelog](CHANGELOG.md) — Full list of firmware bug fixes and improvements.
- [Contributing Guide](CONTRIBUTING.md) — Coding standards and PR instructions.

---

## License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.
