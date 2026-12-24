## UART Events

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. The example uses UART0 (TX on GPIO43, RX on GPIO44). Connect a USB-to-serial converter (3.3 V) to these pins. The logs go to the USB port of the board.
2. Open a serial terminal on the converter at 115200 bps.
3. Run `idf.py build flash monitor`.
4. Send a text, and then send `***` to see the pattern detection.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to use the UART driver events: data received, buffer full, errors and pattern detection. The data received is sent back.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
