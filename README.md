# Smart Home Appliance Controller (Tiva C)

Bare-metal firmware for the TI Tiva C TM4C123GH6PM that controls home appliances, with a Python desktop application for monitoring and control. The board switches a lamp and a wall plug through relays, reads room temperature from a DHT11 sensor, raises an alarm above 30 °C, and reports the temperature and door state over UART to the desktop app, which sends lamp and plug commands back.

| | |
|---|---|
| Course | CSE211 Introduction to Embedded Systems, Ain Shams University |
| Term | Fall 2024 |
| Stack | Embedded C, IAR Embedded Workbench, TivaWare; Python, Tkinter, pyserial |
| Hardware | TM4C123GH6PM, DHT11, 2-channel relay module, buzzer, limit switch |
| Type | Team project, 5 members |
| My role | Temperature module: DHT11 driver, temperature reading and the over-temperature alarm |

## Demo

A one-minute demonstration video is included: [Embedded Systems Project.mp4](Embedded%20Systems%20Project.mp4).

## Features

- Lamp control from a physical switch and from the desktop app (the two inputs are combined, so either can toggle the lamp).
- Wall-plug control from the desktop app.
- Temperature measurement with the DHT11 single-wire protocol and checksum validation.
- Fire alarm output when the temperature rises above 30 °C.
- Door open/closed detection with a timestamped history in the app.
- UART link at 9600 baud, 8N1.

## Architecture

The firmware is a super-loop. Each pass:

1. Handles any command byte waiting on UART0.
2. Reads the manual lamp switch and updates the lamp relay.
3. Reads the DHT11, drives the alarm if the temperature is above 30 °C, and sends the reading.
4. Reads the door switch and sends its state.

| Command byte | Action |
|---|---|
| `0` / `1` | Toggle the lamp |
| `a` / `b` | Plug off / on |

Each peripheral has its own driver module (`Relay`, `temp`, `door`, `switch`, `UART`), which keeps the main loop short.

### Pin map

| Signal | Pin |
|---|---|
| DHT11 data | PC7 |
| Lamp relay / plug relay | PF1 / PF2 |
| Alarm output | PA5 |
| Manual lamp switch | PF3 (pull-up) |
| Door switch | PF4 (pull-up) |
| UART0 RX / TX | PA0 / PA1 |

## Desktop application

`GUI/GUI.py` (Tkinter with the ttkbootstrap theme) reads the serial port on a background thread and shows the door state and its history, the latest temperature with a fire warning, and buttons for the lamp and the plug.

```sh
pip install pyserial ttkbootstrap
python GUI/GUI.py
```

Set `COM_PORT` in `GUI.py` to the board's serial port first.

## Building the firmware

Requirements: IAR Embedded Workbench for Arm and TivaWare C Series 2.2.0.295 installed at `C:\ti\TivaWare_C_Series-2.2.0.295`. Open `Smart_Home/uart_demo.eww`, select the Debug configuration, build and download to the LaunchPad.

## Repository structure

```
Smart_Home/       IAR project and firmware sources (main loop and drivers)
GUI/GUI.py        desktop monitoring and control app
Components/       photos of the components used
Report/           project report (Word)
docs/             project report (PDF)
```

`SysTick.c`, `startup_ewarm.c` and `tm4c123gh6pm.h` come from Texas Instruments lab material and keep their original license headers.

## Documentation

- [Project report](docs/project-report.pdf): requirements, design, wiring diagrams, test results and the work split

## Team

| Member | Responsibility |
|---|---|
| Ahmed Mohamed Mostafa | Temperature module |
| Ahmed Ehab El-Baramony | Relay module |
| Omar Tamer | UART and desktop GUI |
| Ahmed El-Henawy | Switch and door modules |
| Hesham El-Afandi | Hardware wiring |
