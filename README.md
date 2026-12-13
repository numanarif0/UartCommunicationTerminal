# UART Communication Terminal

**A serial port terminal for microcontrollers such as STM32.** A GTKmm desktop application for Windows with a serial layer written directly on the Win32 API.

![C++17](https://img.shields.io/badge/C++17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![GTKmm](https://img.shields.io/badge/GTKmm%204-4A86CF?style=flat-square&logo=gtk&logoColor=white)
![Windows](https://img.shields.io/badge/Win32%20API-0078D6?style=flat-square&logo=windows&logoColor=white)

---

## Features

- **Port scan:** lists the available COM ports
- **Connect / disconnect** to the selected port at 115200 baud, 8N1
- **Win32 serial class** (`serial.hpp/.cpp`) with open, configure, read, write and close, built on `CreateFile`, `DCB`, `SetCommState` and `COMMTIMEOUTS`
- **GTK interface** with a port list, command field, log view and status bar defined in `window.ui`

> **Status:** port scanning and connection management work. Routing the command field and the log view through the serial class is the next step.

## Tech stack

- **Language:** C++17
- **GUI:** [GTKmm 4.0](https://gtkmm.org/)
- **Serial I/O:** Win32 API
- **Build:** Makefile (g++)

## Project structure

```
UartCommunicationTerminal/
├── main.cpp            # Application entry point
├── MainWindow.hpp/.cpp # UI logic: port scan, connection, status
├── serial.hpp/.cpp     # Win32 serial port class
├── window.ui           # GTK UI definition
└── makefile            # Build configuration
```

## Build and run

**Requirements:** MSYS2 / MinGW (g++) on Windows, GTKmm 4.0 (discoverable with `pkg-config`) and `make`.

```bash
make
./arayuz_app.exe
```

---

<sub>Developed by [Numan Arif Deniz](https://github.com/numanarif0) during an embedded software internship.</sub>
