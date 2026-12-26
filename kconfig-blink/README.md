## Kconfig: Options in menuconfig

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py menuconfig` and open *Blink Configuration*.
2. Change the GPIO, the period or the active level. On the LAB01, the LEDs are on GPIO21 and GPIO33.
3. Run `idf.py build flash monitor`.

| Option | Type | In the code |
| ------ | ---- | ----------- |
| LED GPIO | `int` with `range` | `CONFIG_BLINK_GPIO` |
| Period in milliseconds | `int` with `range` | `CONFIG_BLINK_PERIOD_MS` |
| LED active level | `choice` | `CONFIG_BLINK_ACTIVE_HIGH` or `CONFIG_BLINK_ACTIVE_LOW` |
| Show the LED state in the log | `bool` | `CONFIG_BLINK_LOG` |
| Log tag | `string` with `depends on` | `CONFIG_BLINK_LOG_TAG` |

Using another board? See [Using Another Board](../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

The options are in `main/Kconfig.projbuild`. ESP-IDF saves the values in `sdkconfig` and creates `sdkconfig.h`, where each option has the `CONFIG_` prefix.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
