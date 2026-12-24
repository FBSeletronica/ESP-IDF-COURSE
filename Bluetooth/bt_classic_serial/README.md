## Bluetooth Classic - SPP (Serial Port Profile)

**Board:** any board with the original ESP32  
**ESP-IDF:** builds with 6.1 and 5.5

> [!WARNING]
> Bluetooth Classic exists only in the original ESP32. This example does not run on the ESP32-S2 (Franzininho WiFi LAB01), S3, C3 or C6.

### How to use

1. Run `idf.py build flash monitor`.
2. Pair the board with a smartphone and open a Bluetooth serial terminal app.
3. Send `led on` or `led off` to control the LED on GPIO2.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example demonstrates how to use Bluetooth Classic SPP to control an LED with commands sent by a Bluetooth client, such as a smartphone app. The state of the button on GPIO0 is also sent to the client when it changes.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
