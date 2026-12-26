/******************************************************************************
* Kconfig
* This example shows how to create options in menuconfig and use them in the code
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
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"

//a bool option that is off is not defined, so it is tested with #if or #ifdef
#if CONFIG_BLINK_ACTIVE_LOW
#define LED_ON_LEVEL 0
#else
#define LED_ON_LEVEL 1
#endif

void app_main(void)
{
    bool led_on = false;

    gpio_reset_pin(CONFIG_BLINK_GPIO);
    gpio_set_direction(CONFIG_BLINK_GPIO, GPIO_MODE_OUTPUT);

    while (1)
    {
        led_on = !led_on;
        gpio_set_level(CONFIG_BLINK_GPIO, led_on ? LED_ON_LEVEL : !LED_ON_LEVEL);

#if CONFIG_BLINK_LOG
        ESP_LOGI(CONFIG_BLINK_LOG_TAG, "GPIO%d: LED %s", CONFIG_BLINK_GPIO, led_on ? "ON" : "OFF");
#endif

        vTaskDelay(pdMS_TO_TICKS(CONFIG_BLINK_PERIOD_MS / 2));
    }
}
