## WIFI disconnection error reason example

This example shows how to get the reason for disconnection from the wifi network
This code is part of the course "Aprenda programar o ESP32 com ESP-IDF" by Fábio Souza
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

## OpenWeather API key

The HTTP request uses the OpenWeather API. Create your key at https://openweathermap.org/api and set it with:

```bash
idf.py menuconfig
```

Go to `Example Configuration` > `OpenWeather API key`. The key is saved in the local `sdkconfig` file, so do not commit that file.
