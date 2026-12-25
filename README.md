# ESP-IDF Course Examples

This repository contains the example projects used in the course "Academia ESP32 Profissional" by Fábio Souza.

The course is available at:
https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

## What You Will Find Here

The repository is organized as a collection of practical ESP-IDF examples for ESP32 development. The projects cover topics such as:

- GPIO, ADC, DAC, PWM, UART, I2C, SPI, I2S, USB, and timers
- Wi-Fi, MQTT, REST APIs, and ESP-NOW
- FreeRTOS tasks, queues, semaphores, notifications, and software timers
- Memory management, NVS, SPIFFS, LittleFS, and embedded files
- Sleep modes, watchdogs, logging, debugging, and security
- Sensors, external components, unit tests, and reusable project templates

Each project folder contains its own `README.md` with a short explanation of the example and its purpose.

## Repository Structure

Most examples are grouped by topic. Some of the main directories are:

- `ADC`, `DAC`, `GPIO`, `PWM`, `UART`, `I2C`, `SPI`, `I2S`, `USB`
- `WIFI`, `MQTT`, `RESTful_API`, `ESP-NOW`, `Bluetooth`
- `FreeRTOS`, `Memory`, `SLEEP`, `security`, `debugging`
- `Sensores`, `component-registry`, `extern-components`

There are also standalone examples and templates for common development workflows.

## Related Repositories

These parts of the course have their own repositories:

- [ESP-RAINMAKER-COURSE](https://github.com/FBSeletronica/ESP-RAINMAKER-COURSE): ESP RainMaker examples
- [ESP-IDF_OTA](https://github.com/FBSeletronica/ESP-IDF_OTA): OTA updates, rollback, and delta OTA
- [respostas-desafios-academia-esp32](https://github.com/FBSeletronica/respostas-desafios-academia-esp32): solutions for the course challenges

## How To Use

1. Install and configure ESP-IDF on your machine. The course uses ESP-IDF 6.1 (see [ESP-IDF Version](#esp-idf-version)).
2. Open the example project you want to study.
3. Read the local `README.md` inside that project folder.
4. Build and flash the project with the usual ESP-IDF workflow, for example:

```bash
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with the serial port used by your board.

If your board is not the one shown in the example `README.md`, read [Using Another Board](#using-another-board) first.

## ESP-IDF Version

The course uses ESP-IDF 6.1. The examples are being updated to also build with ESP-IDF 5.5. The updated ones show the supported versions in their `README.md`.

You do not need to select a version in the project: it builds with the ESP-IDF version active in your terminal or IDE.

## Using Another Board

Most examples are configured for the Franzininho WiFi LAB01 (ESP32-S2). To use another board:

1. **Select the chip.** Run this inside the example folder, using `esp32`, `esp32s3`, `esp32c3`, `esp32c6`, etc.:

   ```bash
   idf.py set-target esp32s3
   ```

   This command recreates `sdkconfig`, so select the chip before changing anything in `menuconfig`.

2. **Check the console.** The examples send the logs through the native USB port of the ESP32-S2 (`CONFIG_ESP_CONSOLE_USB_CDC`). If your board uses a USB-to-serial converter and nothing shows up in the monitor, run `idf.py menuconfig` and select *Component config > ESP System Settings > Channel for console output > Default: UART0*.

3. **Check the flash size.** The examples use 4 MB. If your board is different, change it in *Serial flasher config > Flash size*.

4. **Change the pins.** GPIO numbers are different on each board. Compare the pins used in the code (or in `menuconfig`) with the pinout of your board, mainly LEDs, buttons, and I2C, SPI, and ADC pins.

5. **Check if the chip has the feature.** For example, the ESP32-S2 has no Bluetooth, only the original ESP32 has Bluetooth Classic, and the DAC exists only in the ESP32 and ESP32-S2.

If the build ends with `app partition is too small`, select *Partition Table > Single factory app (large), no OTA* in `menuconfig`. This happens, for example, with some Wi-Fi examples on the ESP32-C6.

## Who This Repository Is For

This repository is intended for students following the course and for developers who want practical ESP-IDF reference projects for ESP32-based applications.

## Hardware Reference

Most example projects in this repository were developed and tested primarily using the Franzininho WiFi and Franzininho WiFi LAB01 boards.

- Franzininho WiFi:
https://docs.franzininho.com.br/docs/franzininho-wifi/franzininho-wifi
- Franzininho WiFi LAB01:
https://docs.franzininho.com.br/docs/franzininho-wifi-lab01

## Course Link

If you want the complete training, lessons, and guided explanations, visit:

https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/
