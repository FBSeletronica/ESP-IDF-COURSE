## MQTT with TLS

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py menuconfig` and set the network and the base topic in *Example Configuration*. The broker is public: use a topic of your own.
2. Run `idf.py build flash monitor`.
3. In an MQTT client on the computer, connect to `test.mosquitto.org`, port 8886, with TLS, and subscribe to `your-base-topic/uptime`.
4. Change the broker URL to `mqtts://test.mosquitto.org:8883` and flash again. The connection fails, and this is the expected result: the certificate on this port is signed by an authority that ESP-IDF does not know.

| Broker URL | Encrypted | Result |
| ---------- | --------- | ------ |
| `mqtts://test.mosquitto.org:8886` | Yes | Connects |
| `mqtts://test.mosquitto.org:8883` | Yes | Refused by the ESP32: unknown certificate authority |
| `mqtt://test.mosquitto.org:1883` | No | Connects, but anyone on the way can read the messages |

TLS protects the connection. It does not decide who can use the broker: in a real project, also use a user name and password or client certificates.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example uses the certificate bundle of ESP-IDF, a list of known certificate authorities. The same function, `esp_crt_bundle_attach`, is used for HTTPS with `esp_http_client`. The code does not check if the certificate has expired. For this, set the clock (see [sntp-clock](../../WIFI/sntp-clock)) and enable `CONFIG_MBEDTLS_HAVE_TIME_DATE`.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
