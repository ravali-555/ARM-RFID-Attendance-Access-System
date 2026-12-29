# RFID Attendance & Access Management | ARM7

**LPC2129 · Embedded C · Linux · Real-Time Attendance Logging**

![ARM7](https://img.shields.io/badge/ARM7-LPC2129-2563eb?style=for-the-badge) ![C](https://img.shields.io/badge/Language-C-475569?style=for-the-badge) ![Linux](https://img.shields.io/badge/Host-Linux-eab308?style=for-the-badge)

## About the project

A hardware–software prototype that combines RFID identification, real-time clock interfacing and Linux file handling to automate employee attendance. The LPC2129 receives card IDs through UART interrupts, checks registered cards and sends timestamped records to a Linux application. An active-low LED indicates invalid cards.

## System design

```mermaid
flowchart LR
    A[EM-18 RFID Reader] -->|UART0 RX| B[LPC2129 ARM7]
    C[RTC DS3231] <-->|I2C| B
    B -->|GPIO| D[Invalid Card LED]
    B -->|UART0 TX| E[Linux C Application]
    F[Employee Master File] --> E
    E --> G[IN / OUT Attendance Log]
```

## Key capabilities

| Embedded firmware | Linux application |
|---|---|
| Interrupt-driven RFID reception | Serial record parsing |
| Registered card comparison | Employee name lookup |
| RTC timestamp acquisition | Alternating IN / OUT status |
| Invalid-card LED indication | Persistent attendance file |

## Hardware and development tools

| Hardware | Software |
|---|---|
| LPC2129 ARM7TDMI-S | Keil uVision |
| EM-18 125 kHz RFID reader and cards | Embedded C |
| DS3231 RTC (per submission PPT) | Flash Magic |
| LED and current-limiting resistor | Linux and GCC |
| Compatible serial adapter | C / POSIX serial I/O |

## Hardware pin connections


The following connections use the LPC2129 logical GPIO pin names, not physical package pin numbers.

| Module | Module pin | LPC2129 / destination | Function |
|---|---|---|---|
| EM-18 RFID reader | TX (serial output) | P0.1 (RXD0) | Receive RFID card ID |
| EM-18 RFID reader | VCC | Regulated 5 V supply | Reader power |
| EM-18 RFID reader | GND | Common GND | Ground |
| DS3231 RTC | SCL | P0.2 (SCL) | I2C clock |
| DS3231 RTC | SDA | P0.3 (SDA) | I2C data |
| DS3231 RTC | VCC | Compatible 3.3 V supply | RTC power |
| DS3231 RTC | GND | Common GND | Ground |
| Active-low LED | Cathode | P0.17 | Invalid-card indication |
| Active-low LED | Anode | 3.3 V through current-limiting resistor | LED supply |
| USB-to-UART adapter | RX | P0.0 (TXD0) | Receive attendance records on Linux PC |
| USB-to-UART adapter | GND | Common GND | Serial reference ground |

**Connection notes:**
- UART0 operates at 9600 baud. Use a compatible TTL-level serial interface, not a direct RS-232 voltage connection.
- Verify the EM-18 output voltage and use level conversion if required by the board input specifications.
- SDA and SCL require pull-up resistors to a compatible logic supply; check existing module pull-ups before adding more.
- The LED is active-low: logic 0 turns it ON and logic 1 turns it OFF.
- Keep the adapter TX disconnected from RXD0 during RFID operation to avoid contention with the EM-18 output.
- These are logical signal connections inferred from the firmware and documented hardware; verify board connector labels, RTC model and supply voltages against the actual setup.

## Communication interfaces

| Interface | Purpose |
|---|---|
| UART0 (9600 baud) | RFID reception and host transmission |
| I2C | RTC register access |
| GPIO | Active-low LED control |
| UART interrupt | Asynchronous card reception |

## Source code guide


| File | Function |
|---|---|
| `main3.c` | Firmware initialization, card validation and data transmission |
| `header.h` | Shared declarations and data types |
| `delay.c` | Delay routines |
| `i2c_d.c` | I2C communication driver |
| `rtc2.c` | RTC reading and timestamp formatting |
| `uart0_driver.c` | UART0 initialization and serial communication |
| `uart0_int.c` | Interrupt-based RFID reception |
| `file1.c` | Linux serial reception, employee lookup and attendance logging |

## Getting started

Clone the repository:

```bash
git clone https://github.com/ravali-555/ARM-RFID-Attendance-Access-System.git
cd ARM-RFID-Attendance-Access-System
```


### Embedded firmware

1. Create a Keil uVision project targeting LPC2129.
2. Add the firmware source files, header and appropriate startup file.
3. Configure the board clock and generate the HEX file.
4. Flash the firmware using Flash Magic or a compatible programmer.
5. Connect the RFID reader, RTC, LED and PC serial interface using the board's pin configuration and appropriate voltage levels.
6. Initialize the RTC with the correct date and time before use.

### Linux application

```bash
gcc -Wall file1.c -o attendance
./attendance
```

Configure the serial device and employee database according to the definitions in `file1.c`. Ensure the user has permission to access the serial port. Use matching demonstration card IDs in the firmware and employee database.

Run the GCC commands from the directory containing `file1.c`; source filenames may need to be renamed to remove duplicate download suffixes.

## Example attendance record

Illustrative output (fictional employee and card ID):

```text
SCAN YOUR RFID CARD
Employee Name: Employee1
Employee1    IN  TIME 09:00:00 29/12/2026 TUESDAY ID 000000000001
Employee1    OUT TIME 17:00:00 29/12/2026 TUESDAY ID 000000000001
```

## Project documentation and demo

The repository includes the project submission presentation (`RFID_project.pptx`) and demonstration video (`project_video.mp4`). Open these files from their uploaded locations in the repository.

## Engineering concepts demonstrated

- Register-level ARM7 programming and modular device drivers
- UART interrupts, I2C transactions and GPIO control
- RTC BCD conversion and timestamp formatting
- Linux serial communication, string processing and persistent file I/O

## Limitations and next steps

This prototype provides LED-based access indication, not a physical door lock. IN/OUT alternation is based on stored scan history rather than a daily reset. RFID identifiers alone are not strong authentication. Future improvements include duplicate-scan filtering, working-hour calculation, daily reports, database integration and stronger authentication.

## Contributor

**[K Ravali](https://github.com/ravali-555)**

Developed as an embedded systems team project.

> Before publishing, replace actual RFID IDs and employee records with fictional examples. Do not commit private attendance logs.
