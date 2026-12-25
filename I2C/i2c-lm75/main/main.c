/******************************************************************************
*  I2C LM75 Read Temperature
* This example shows how to read temperature from LM75 using I2C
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

static const char *tag = "LM75";

//define for i2c
#define I2C_MASTER_SCL_IO           9           //gpio number for i2c clock - SCL
#define I2C_MASTER_SDA_IO           8           //gpio number for i2c data - SDA
#define I2C_MASTER_NUM              I2C_NUM_0   //i2c controller number
#define I2C_MASTER_FREQ_HZ          400000      //i2c clock frequency
#define I2C_TIMEOUT_MS              1000        //maximum time to wait for the sensor

//define for LM75
#define LM75_ADDRESS    0x48                    //LM75 address
#define LM75_REG_TEMP   0x00                    //LM75 temperature register

//create the i2c bus and add the LM75 to it
static i2c_master_dev_handle_t lm75_init(void)
{
    //the bus: pins shared by all the devices
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_MASTER_NUM,                 //set the controller
        .sda_io_num = I2C_MASTER_SDA_IO,            //set SDA pin
        .scl_io_num = I2C_MASTER_SCL_IO,            //set SCL pin
        .clk_source = I2C_CLK_SRC_DEFAULT,          //default clock source
        .glitch_ignore_cnt = 7,                     //typical value for the noise filter
        .flags.enable_internal_pullup = true,       //enable pullup on SDA and SCL
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));

    //the device: each one has its own address and clock frequency
    const i2c_device_config_t device_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,      //7-bit address
        .device_address = LM75_ADDRESS,             //address without the read/write bit
        .scl_speed_hz = I2C_MASTER_FREQ_HZ,         //set clock frequency
    };
    i2c_master_dev_handle_t lm75;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &device_config, &lm75));

    return lm75;
}

//read the temperature in celsius
static esp_err_t lm75_read_temperature(i2c_master_dev_handle_t lm75, float *temperature)
{
    const uint8_t reg = LM75_REG_TEMP;
    uint8_t raw_temp[2];                            //array for temperature raw data

    //write the register address and read 2 bytes
    esp_err_t err = i2c_master_transmit_receive(lm75, &reg, sizeof(reg), raw_temp, sizeof(raw_temp), I2C_TIMEOUT_MS);
    if (err != ESP_OK)
    {
        return err;
    }

    //the temperature is a 9-bit two's complement value, left aligned in 16 bits (0.5 C per bit)
    int16_t raw = (int16_t)(((raw_temp[0] << 8) | raw_temp[1]) & 0xFF80);   //discard the 7 unused bits
    *temperature = (raw / 128) * 0.5f;                                      //calculate temperature in celsius
    return ESP_OK;
}

void app_main(void)
{
    ESP_LOGI(tag, "Starting I2C");
    i2c_master_dev_handle_t lm75 = lm75_init();
    ESP_LOGI(tag, "I2C started");

    while (1)
    {
        float temperature;
        esp_err_t err = lm75_read_temperature(lm75, &temperature);

        if (err == ESP_OK)
        {
            ESP_LOGI(tag, "Temperature: %.1f", temperature);
        }
        else
        {
            ESP_LOGE(tag, "Read failed: %s", esp_err_to_name(err));     //sensor did not answer
        }

        vTaskDelay(pdMS_TO_TICKS(1000));                                //delay 1 second
    }
}
