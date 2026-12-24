## Watchdog Timer

**Board:** any ESP32 board  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Connect a button between GPIO2 and GND.
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to use the Task Watchdog Timer. Task1 is added to the watchdog with `esp_task_wdt_add` and resets it on each loop. If the task takes longer than the timeout (2.5 seconds) to do it, the watchdog reports the problem.

Each press of the button on GPIO2 increments a counter in the ISR. After 100 presses the ISR enters an infinite loop on purpose, to show what the watchdog does when the system hangs.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
