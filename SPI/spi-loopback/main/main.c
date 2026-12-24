/******************************************************************************
* SPI loopback
* This example shows how to configure the SPI master and exchange data.
* With a jumper between MOSI and MISO, the ESP32 receives what it sends.
* This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
* The course is available on https://cursos.embarcados.com.br
*
* This example code Creative Commons Attribution 4.0 International License.
* When using the code, you must keep the above copyright notice,
* this list of conditions and the following disclaimer in the source code.
* (http://creativecommons.org/licenses/by/4.0/)

* Author: Fábio Souza
* This code is for teaching purposes only.
* No warranty of any kind is provided.
*******************************************************************************/
#include <stdio.h>
#include <string.h>

//freeRTOS includes
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

//ESP32 includes
#include "driver/spi_master.h"
#include "esp_attr.h"
#include "esp_log.h"

//pin mapping
#define SPI_CS_PIN      34          //GPIO34
#define SPI_MOSI_PIN    35          //GPIO35 - connect to MISO
#define SPI_SCLK_PIN    36          //GPIO36
#define SPI_MISO_PIN    37          //GPIO37 - connect to MOSI

//SPI configuration
#define SPI_HOST_ID     SPI2_HOST
#define SPI_CLOCK_HZ    (1 * 1000 * 1000)   //1 MHz
#define SPI_MODE        0                   //CPOL = 0, CPHA = 0
#define BUFFER_SIZE     32                  //bytes

static const char *TAG = "SPI";

//buffers used by the DMA: internal RAM, aligned to 4 bytes
DMA_ATTR static uint8_t tx_buffer[BUFFER_SIZE];
DMA_ATTR static uint8_t rx_buffer[BUFFER_SIZE];

//initialize the bus and add one device to it
static spi_device_handle_t spi_init(void)
{
    //the bus: pins shared by all the devices
    const spi_bus_config_t bus_config = {
        .mosi_io_num = SPI_MOSI_PIN,
        .miso_io_num = SPI_MISO_PIN,
        .sclk_io_num = SPI_SCLK_PIN,
        .quadwp_io_num = -1,                //not used
        .quadhd_io_num = -1,                //not used
        .max_transfer_sz = BUFFER_SIZE,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI_HOST_ID, &bus_config, SPI_DMA_CH_AUTO));

    //the device: each one has its own CS pin, clock and mode
    const spi_device_interface_config_t device_config = {
        .clock_speed_hz = SPI_CLOCK_HZ,
        .mode = SPI_MODE,
        .spics_io_num = SPI_CS_PIN,
        .queue_size = 1,
    };
    spi_device_handle_t device;
    ESP_ERROR_CHECK(spi_bus_add_device(SPI_HOST_ID, &device_config, &device));

    int freq_khz = 0;
    ESP_ERROR_CHECK(spi_device_get_actual_freq(device, &freq_khz));
    ESP_LOGI(TAG, "Bus ready. Clock: %d kHz, mode: %d", freq_khz, SPI_MODE);

    return device;
}

void app_main(void)
{
    int counter = 0;
    spi_device_handle_t device = spi_init();

    while (1)
    {
        memset(tx_buffer, 0, sizeof(tx_buffer));
        memset(rx_buffer, 0, sizeof(rx_buffer));
        snprintf((char *)tx_buffer, sizeof(tx_buffer), "Hello SPI %d", counter++);

        //SPI is full duplex: one bit is received for each bit sent
        spi_transaction_t transaction = {
            .length = sizeof(tx_buffer) * 8,    //length in bits, not in bytes
            .tx_buffer = tx_buffer,
            .rx_buffer = rx_buffer,
        };
        ESP_ERROR_CHECK(spi_device_transmit(device, &transaction));

        ESP_LOGI(TAG, "Sent: %s", (char *)tx_buffer);
        if (memcmp(tx_buffer, rx_buffer, sizeof(tx_buffer)) == 0)
        {
            ESP_LOGI(TAG, "Received: %s", (char *)rx_buffer);
        }
        else
        {
            ESP_LOGW(TAG, "Received data is different. Check the jumper between GPIO%d and GPIO%d", SPI_MOSI_PIN, SPI_MISO_PIN);
            ESP_LOG_BUFFER_HEX(TAG, rx_buffer, sizeof(rx_buffer));
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
