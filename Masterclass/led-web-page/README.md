## LED Web Page

**Board:** Franzininho WiFi (ESP32-S2) or any board with an ESP32 and Wi-Fi  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. If your board is not an ESP32-S2, select the chip, for example `idf.py set-target esp32`.
2. Check the LED pin in the table below. To change it, run `idf.py menuconfig` and open *Example Configuration*.
3. Run `idf.py build flash monitor`.
4. On your phone, connect to the network `ESP32-Masterclass`, with the password `esp32led`.
5. Open `http://192.168.4.1` in the browser and use the buttons.

| Chip | Default LED pin |
| ---- | --------------- |
| ESP32-S2 | GPIO21 |
| ESP32 | GPIO2 |
| Others | GPIO10 |

If your board has no LED on that pin, connect one in series with a 330 Ω resistor, between the pin and GND. The addressable RGB LED (WS2812) of some boards does not work with this example.

### The page does not open?

- Type the full address, with `http://`.
- The network has no internet access. If the phone asks, stay connected to it, or turn off the mobile data.

The network name and password are in *Example Configuration*. The password needs at least 8 characters. Change it before using this code outside of a test.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from the `sdkconfig.defaults` files.

### About

The board creates its own Wi-Fi network and serves a web page that turns an LED on and off. It does not need a router or the internet.

This code is part of the free course "Masterclass ESP32" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/crie-o-seu-primeiro-projeto-com-esp-idf/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
