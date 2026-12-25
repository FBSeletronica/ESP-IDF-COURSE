## SPI Loopback

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Connect GPIO35 (MOSI) to GPIO37 (MISO) with a jumper. No other device is needed.
2. Run `idf.py build flash monitor`.
3. Remove the jumper with the example running. The console shows a warning, because the received data is different.

| Signal | GPIO |
| ------ | ---- |
| CS     | 34   |
| MOSI   | 35   |
| SCLK   | 36   |
| MISO   | 37   |

GPIO35 and GPIO36 also go to the TFT display connector of the LAB01. Remove the display, if there is one, before running the example.

On other chips, change the pins in `main/main.c`. On the original ESP32, for example, GPIO34 to GPIO39 are inputs only.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example shows how to use the SPI peripheral as master: it initializes the bus, adds a device and exchanges data in full duplex. With MOSI connected to MISO, the ESP32 receives the same message it sends.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
