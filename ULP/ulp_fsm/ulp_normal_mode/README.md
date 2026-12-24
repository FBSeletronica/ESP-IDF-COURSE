## ULP - Counting Button Presses with the CPU Running

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py build flash monitor`.
2. Press the button on GPIO4 5 times.

Using another board? See [Using Another Board](../../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to use the ULP coprocessor while the main CPU is running. The ULP program counts the presses of a button and interrupts the main CPU every 5 presses. The LED on GPIO21 changes state every 2 seconds, or right after the 5 presses.

The ULP code, written in assembly, is in the `main/ulp` folder.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
