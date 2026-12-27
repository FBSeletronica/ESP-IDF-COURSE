## REST API

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Run `idf.py menuconfig` and set the network in *Example Configuration*.
2. Run `idf.py build flash monitor` and wait for the IP address.
3. On a computer in the same network, send the requests:

```bash
curl -i http://esp32.local/api/v1/info
curl -i -X PUT --data @on.json http://esp32.local/api/v1/light
curl -i http://esp32.local/api/v1/light
```

`on.json` has the brightness of the LED on GPIO21, from 0 to 100: `{"brightness": 50}`. In Windows PowerShell, use `curl.exe` and write the file name as `"@on.json"`.

If `esp32.local` does not work, use the IP address shown in the log.

| Resource | Method | Answer |
| -------- | ------ | ------ |
| `/api/v1/info` | GET | Chip, uptime in seconds and free heap |
| `/api/v1/light` | GET | Current brightness |
| `/api/v1/light` | PUT | New brightness, or error 400 if the value is not valid |

The API has no password: use it only in a network you trust.

Using another board? See [Using Another Board](../../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### About

This example creates an HTTP server with a small REST API and uses mDNS, so the board has a name in the local network. For a web page made with Vue and stored in the flash, see the [restful_server](https://github.com/espressif/esp-idf/tree/v6.1/examples/protocols/http_server/restful_server) example of ESP-IDF.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
