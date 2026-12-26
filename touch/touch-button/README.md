## Touch Button

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py build flash monitor`.
2. Do not touch the pads for the first 2 seconds: the code measures them to set the thresholds.
3. Touch the T6 and T7 contacts, on the edge of the board. Each touch changes one LED:

| Pad | GPIO | LED |
| --- | ---- | --- |
| T6 | 6 | GPIO21 |
| T7 | 7 | GPIO33 |

If a touch is not detected, or if the LEDs change by themselves, hold a finger on a pad and compare the readings in the log. Then change *Example Configuration > Touch threshold* in `idf.py menuconfig`.

In the ESP32, the example uses GPIO33 and GPIO32 as pads, and the LEDs are on GPIO2 and GPIO4. The ESP32-C3 and the ESP32-C6 have no touch sensor.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example uses the `esp_driver_touch_sens` driver. In the ESP32-S2 and ESP32-S3, the reading goes up with the touch. In the ESP32, it goes down.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
