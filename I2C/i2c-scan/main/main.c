/******************************************************************************
*  I2C Scan
* This example shows how to use the I2C peripheral to scan for I2C devices.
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
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

static const char *tag = "I2C Scanner";  //tag for logging

//define for i2c
#define I2C_MASTER_SCL_IO           9           //gpio number for i2c clock - SCL
#define I2C_MASTER_SDA_IO           8           //gpio number for i2c data - SDA
#define I2C_MASTER_NUM              I2C_NUM_0   //i2c controller number
#define I2C_TIMEOUT_MS              50          //maximum time to wait for an answer

#define I2C_FIRST_ADDRESS           0x08        //addresses below and above this range are reserved
#define I2C_LAST_ADDRESS            0x77

//main function
void app_main(void)
{
    int devices = 0;            //number of devices found

    ESP_LOGI(tag, "Starting I2C");

    //i2c bus configuration
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,                 //set the controller
        .sda_io_num = I2C_MASTER_SDA_IO,            //set SDA pin
        .scl_io_num = I2C_MASTER_SCL_IO,            //set SCL pin
        .clk_source = I2C_CLK_SRC_DEFAULT,          //default clock source
        .glitch_ignore_cnt = 7,                     //typical value for the noise filter
        .flags.enable_internal_pullup = true,       //enable pullup on SDA and SCL
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));     //create the bus

    ESP_LOGI(tag, "Scanning I2C addresses...");

    for (uint16_t address = I2C_FIRST_ADDRESS; address <= I2C_LAST_ADDRESS; address++)
    {
        esp_err_t err = i2c_master_probe(bus, address, I2C_TIMEOUT_MS);     //check if there is an answer in this address

        if (err == ESP_OK)
        {
            ESP_LOGI(tag, "Found = 0x%02X", address);
            devices++;
        }
        else if (err == ESP_ERR_TIMEOUT)
        {
            ESP_LOGE(tag, "Bus error. Check the wiring and the pull-up resistors");
            break;
        }
    }

    ESP_LOGI(tag, "Scanner finished. Devices found: %d", devices);
}
