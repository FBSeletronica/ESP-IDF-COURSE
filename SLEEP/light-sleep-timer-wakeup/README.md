## Light Sleep with Timer Wakeup

**Board:** any ESP32 board  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Connect a button between GPIO39 and GND, with an external pull-up resistor (10 kΩ) to 3.3 V. GPIO39 has no internal pull resistor in the ESP32.
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to wake up the chip from light sleep with a timer, every 5 seconds. The GPIO wakeup is also enabled. After a timer wakeup, the chip stays awake for 5 seconds so you can compare the current consumption.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
