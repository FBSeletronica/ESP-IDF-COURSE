## MQTT Last Will and Testament (LWT)

**Placa:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** compila no 6.1 e no 5.5

### Como usar

1. Rode `idf.py menuconfig` e preencha a rede em *WiFi Configuration* e o broker em *MQTT Configuration*.
2. Rode `idf.py build flash monitor`.

No ESP-IDF 6, a primeira compilação baixa o componente MQTT e precisa de internet.

Ao trocar de versão do ESP-IDF, apague a pasta `build` e os arquivos `sdkconfig` e `dependencies.lock` antes de compilar. As configurações da placa voltam do `sdkconfig.defaults`; a rede Wi-Fi precisa ser preenchida de novo.

### Sobre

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
