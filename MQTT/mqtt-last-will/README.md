## MQTT Last Will and Testament (LWT)

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py menuconfig` and set the network in *WiFi Configuration* and the broker in *MQTT Configuration*.
2. Run `idf.py build flash monitor`.

With ESP-IDF 6, the first build downloads the MQTT component and needs an internet connection.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`; the Wi-Fi network must be set again.

### About

This example shows how to use MQTT Last Will and Testament (LWT) feature.
This code is part of the course "Programe o ESP32 com ESP-IDF" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License.
When using the code, you must keep the above copyright notice,
this list of conditions and the following disclaimer in the source code.
(http://creativecommons.org/licenses/by/4.0/)

Author: Fábio Souza
This code is for teaching purposes only.
No warranty of any kind is provided.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
