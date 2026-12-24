##  Bluetooth LE GATT Server Example - revised

**Board:** ESP32 or another chip with Bluetooth LE, such as ESP32-C3, ESP32-C6 or ESP32-S3. It does not run on the Franzininho WiFi LAB01 (ESP32-S2).  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py set-target esp32` (or the chip of your board).
2. Run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example creates a GATT server with: 
 - GAP (name, flags, advertising params/fields)
 - GATT (services, characteristics, descriptors)
 - Heart Rate Service (0x180D)
 - Battery Service (0x180F)
 - LED Control Service (custom UUID)
 - Uses NimBLE stack on ESP32
 - Simulates heart rate and battery level
 - Controls an LED via a writable characteristic
 
  I revised from the original example to better structure and comments. 
  Now the code is more modular and easier to understand and add new services.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/
This example code Creative Commons Attribution 4.0 International License.
When using the code, you must keep the above copyright notice,
this list of conditions and the following disclaimer in the source code.
(http://creativecommons.org/licenses/by/4.0/)

- Author: Fábio Souza
- This code is for teaching purposes only.
- No warranty of any kind is provided.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
