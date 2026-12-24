# Debugging with the IDF Tools

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. The logs use UART0 (TX on GPIO43, RX on GPIO44). Connect a USB-to-serial converter to these pins.
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how the ESP-IDF tools help to find an error. The code has a **division by zero on purpose**: the program prints `Hello world!`, stops with a *Guru Meditation Error* and restarts.

In the monitor, look at the error type (`IntegerDivideByZero`), the registers and the *Backtrace*. `idf.py monitor` decodes the addresses and shows the file and the line where the error happened.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
