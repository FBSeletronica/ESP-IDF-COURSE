## Enabling Flash Encryption (Development Mode)

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

> [!WARNING]
> Flash encryption burns eFuses, and this change is permanent. Even in development mode, the number of times you can go back to a flash without encryption is limited. Do not use your main board.

### How to use

1. The logs use UART0 (TX on GPIO43, RX on GPIO44). Connect a USB-to-serial converter (3.3 V) to these pins.
2. Use a board only for this test.
3. Run `idf.py build flash monitor`.
4. After the first flash, use `idf.py encrypted-flash monitor` to update the firmware.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to enable flash encryption. It stores the same data as the [bin-no-cripto](../bin-no-cripto) example, so you can read the flash before and after and compare the results.

All the credentials in this folder are fictitious.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
