/******************************************************************************
* WS2812 with RMT
* This example shows how to use the RMT peripheral to control addressable LEDs
*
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
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/rmt_tx.h"
#include "esp_log.h"
#include "sdkconfig.h"

#define RESOLUTION_HZ   10000000        //1 tick = 0.1 us
#define FRAME_MS        20              //also the time in low level that ends each frame

static const char *TAG = "WS2812";

static uint8_t pixels[CONFIG_WS2812_COUNT * 3];     //green, red and blue of each LED

static void set_pixel(int index, uint8_t red, uint8_t green, uint8_t blue)
{
    pixels[index * 3 + 0] = green * CONFIG_WS2812_BRIGHTNESS / 100;
    pixels[index * 3 + 1] = red * CONFIG_WS2812_BRIGHTNESS / 100;
    pixels[index * 3 + 2] = blue * CONFIG_WS2812_BRIGHTNESS / 100;
}

//converts a position in the color wheel (0 to 255) to red, green and blue
static void set_color(int index, uint8_t position)
{
    if (position < 85)
    {
        set_pixel(index, 255 - position * 3, position * 3, 0);
    }
    else if (position < 170)
    {
        position -= 85;
        set_pixel(index, 0, 255 - position * 3, position * 3);
    }
    else
    {
        position -= 170;
        set_pixel(index, position * 3, 0, 255 - position * 3);
    }
}

void app_main(void)
{
    //channel: pin and time base
    rmt_channel_handle_t channel;
    rmt_tx_channel_config_t channel_config = {
        .gpio_num = CONFIG_WS2812_GPIO,
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = RESOLUTION_HZ,
        .mem_block_symbols = 64,
        .trans_queue_depth = 4,
    };
    ESP_ERROR_CHECK(rmt_new_tx_channel(&channel_config, &channel));

    //encoder: converts each bit of the data into a pulse
    rmt_encoder_handle_t encoder;
    rmt_bytes_encoder_config_t encoder_config = {
        .bit0 = {
            .level0 = 1, .duration0 = 3,        //0.3 us high
            .level1 = 0, .duration1 = 9,        //0.9 us low
        },
        .bit1 = {
            .level0 = 1, .duration0 = 9,        //0.9 us high
            .level1 = 0, .duration1 = 3,        //0.3 us low
        },
        .flags.msb_first = 1,
    };
    ESP_ERROR_CHECK(rmt_new_bytes_encoder(&encoder_config, &encoder));
    ESP_ERROR_CHECK(rmt_enable(channel));

    rmt_transmit_config_t transmit_config = {
        .loop_count = 0,
    };
    uint8_t offset = 0;

    ESP_LOGI(TAG, "%d LEDs on GPIO%d", CONFIG_WS2812_COUNT, CONFIG_WS2812_GPIO);
    while (1)
    {
        for (int i = 0; i < CONFIG_WS2812_COUNT; i++)
        {
            set_color(i, offset + i * 256 / CONFIG_WS2812_COUNT);
        }

        ESP_ERROR_CHECK(rmt_transmit(channel, encoder, pixels, sizeof(pixels), &transmit_config));
        ESP_ERROR_CHECK(rmt_tx_wait_all_done(channel, portMAX_DELAY));

        offset++;
        vTaskDelay(pdMS_TO_TICKS(FRAME_MS));
    }
}
