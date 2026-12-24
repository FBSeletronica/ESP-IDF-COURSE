## Create Task Pinned To Core

**Board:** a board with a dual-core chip, such as ESP32 or ESP32-S3  
**ESP-IDF:** builds with 6.1 and 5.5

> [!NOTE]
> The ESP32-S2 of the Franzininho WiFi LAB01 has a single core, so this example does not apply to it.

### How to use

1. Connect LEDs to GPIO14 and GPIO21, or change the pins in `main/main.c`.
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to create tasks pinned to a specific core with `xTaskCreatePinnedToCore`. The LEDs are on GPIO14 and GPIO21.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
