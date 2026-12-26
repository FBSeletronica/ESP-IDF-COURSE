## WS2812 with RMT

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Connect a WS2812 strip or module with 8 LEDs:

| WS2812 | Board |
| ------ | ----- |
| DIN | GPIO16, with a 330 ohm resistor in series |
| 5V | 5 V |
| GND | GND |

2. If the number of LEDs is different, change it in *Example Configuration*, in `idf.py menuconfig`.
3. Run `idf.py build flash monitor`. The LEDs show a moving rainbow.

At full brightness, each LED can use up to 60 mA. The example uses 10%. For more than 8 LEDs, use an external 5 V power supply and connect its GND to the GND of the board.

If the colors flicker or the first LED does not respond, the 3.3 V signal is too low for the strip. Use a level shifter, such as the 74AHCT125, or a very short wire.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

The RMT peripheral creates precise pulses without using the CPU. A bytes encoder converts each bit into the pulse expected by the WS2812. For a ready-to-use component, see [led_strip](https://components.espressif.com/components/espressif/led_strip).

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
