# Core Dump

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. The logs use UART0 (TX on GPIO43, RX on GPIO44). Connect a USB-to-serial converter to these pins.
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to use the core dump to find the cause of a crash. The code creates a task with a stack that is too small **on purpose**, so the program crashes. Other failures are in the code, commented out: null pointer, division by zero, double free and a task that blocks the CPU. Enable one at a time.

After the crash, read the core dump with:

- `idf.py coredump-info`: shows a summary with the state of the tasks.
- `idf.py coredump-debug`: opens the core dump in GDB.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
