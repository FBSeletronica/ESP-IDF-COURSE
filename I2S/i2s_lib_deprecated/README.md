# I2S example - old version of I2S driver

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** 5.5 only. It does not build with 6.x

> [!WARNING]
> This example uses the legacy I2S driver (`driver/i2s.h`), which was removed in ESP-IDF 6. It is kept as a reference for older projects. For new projects, use [i2s_mic_inmp441_read](../i2s_mic_inmp441_read), which reads the same microphone with the current driver (`driver/i2s_std.h`) and builds with 6.1 and 5.5.

### How to use

1. Connect the INMP441: SCK to GPIO34, WS to GPIO35 and SD to GPIO33.
2. With ESP-IDF 5.5, run `idf.py build flash monitor`.

Using another board? See [Using Another Board](../../README.md#using-another-board).

### About

This example shows how to read the INMP441 I2S microphone and send the data to the serial port.
The INMP441 is a high performance, low power, digital output, omnidirectional MEMS microphone with bottom port.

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
