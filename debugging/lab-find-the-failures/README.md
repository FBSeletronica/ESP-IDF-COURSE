## LAB - Find the Three Failures

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py build flash monitor`. The LED on GPIO12 blinks.
2. Press the button on GPIO2. The board restarts.
3. Press the button on GPIO3. The board restarts for another reason.
4. Press the button on GPIO4. The board does not restart, but the LED stops. Wait at least 5 seconds and read the log. Then press RESET.
5. After each restart, close the monitor and run `idf.py coredump-info` to see which task failed and in which line. If the port does not respond, hold BOOT, press RESET and run it again.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This project compiles, but it has three failures **on purpose**. For each one, write down the task, the line and the cause before you correct the code. The lab ends when the three buttons work and the LED never stops blinking.

The core dump is saved in the flash, so you can read it after the restart. It keeps only the last failure.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
