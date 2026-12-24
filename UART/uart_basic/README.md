## UART Basic

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. The example uses UART0 (TX on GPIO43, RX on GPIO44). Connect a USB-to-serial converter (3.3 V) to these pins. The logs go to the USB port of the board.
2. Open a serial terminal on the converter at 9600 bps.
3. Run `idf.py build flash monitor`.
4. Type a text in the terminal and see it in the log.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to configure UART0 and UART1 to send and receive data. It sends a message 5 times on UART0. After that, everything received on UART0 is printed in the log and sent to UART1 (TX on GPIO10, RX on GPIO11, 115200 bps).

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
