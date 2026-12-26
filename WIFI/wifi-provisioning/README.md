## Wi-Fi Provisioning

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Install the *ESP SoftAP Provisioning* app: [Android](https://play.google.com/store/apps/details?id=com.espressif.provsoftap) or [iOS](https://apps.apple.com/app/id1474040630).
2. Run `idf.py build flash monitor`. The console shows a QR code.
3. In the app, choose to provision a new device and scan the QR code. If it does not fit on the screen, open the link shown below it.
4. Choose your 2.4 GHz network and type the password. The console shows the IP address.
5. Reset the board: it connects by itself, because the network is saved in the flash.
6. Hold BOOT for 3 seconds, with the example running, and release it. The board erases the network and starts again.

The phone and the board exchange the password with encryption. The proof of possession, in *Example Configuration*, is in the QR code. In a product, use a different one for each board, on its label.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example creates a temporary Wi-Fi network (SoftAP) to receive the credentials, so it also works on chips without Bluetooth, such as the ESP32-S2. On chips with Bluetooth LE, the same component can use it instead.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
