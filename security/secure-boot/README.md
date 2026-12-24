## Secure Boot example

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

> **WARNING: this example changes the chip permanently.** On the first boot it burns eFuses to enable Secure Boot V2 and flash encryption in release mode. This cannot be undone: the board will only run firmware signed with the same key, and it can no longer be flashed with plaintext firmware over the serial port. Use a board that you can dedicate to this test.
>
> The key `secure_boot_signing_key.pem` is public and exists only for this lesson. Never use it in a product.

### How to use

1. Run `idf.py menuconfig` and set the network in *Example Connection Configuration*.
2. Read the warning above, then follow the lesson to build and flash the bootloader, the partition table and the application.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

   This example demonstrates how to enable secure boot and Flash encryption
   on ESP32-S2. It includes a simple OTA update mechanism using HTTPS.

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.

## Configuration

Github URL
https://raw.githubusercontent.com/FBSeletronica/ESP-IDF_OTA/main/ota-advanced/bin/ota-advanced.bin

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
