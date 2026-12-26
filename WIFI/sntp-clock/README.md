## SNTP Clock

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py menuconfig` and set the network in *Example Configuration*. The time zone is already the one of Brasilia, UTC-3.
2. Run `idf.py build flash monitor`.
3. The console shows the date and time every 5 seconds.
4. Turn off the router: the clock keeps running, because the ESP32 counts the time by itself.

The clock is adjusted again every hour. To change this, use *Component config > LWIP > SNTP* in `menuconfig`.

| Place | Time zone |
| ----- | --------- |
| Brasilia | `<-03>3` |
| Manaus | `<-04>4` |
| Rio Branco | `<-05>5` |

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example gets the time from an NTP server and shows the local time. The clock keeps the time after a software reset, but not after a power loss.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
