/******************************************************************************
* Touch button
* This example shows how to use the touch sensor to control LEDs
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
#include <inttypes.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "driver/touch_sens.h"
#include "esp_log.h"
#include "sdkconfig.h"

#define PAD_COUNT       2
#define INITIAL_SCANS   3

typedef struct {
    int channel;
    int led;
} pad_t;

#if CONFIG_IDF_TARGET_ESP32

//ESP32: the reading goes down with the touch
#define PAD_DATA_TYPE   TOUCH_CHAN_DATA_TYPE_SMOOTH
#define SAMPLE_CONFIG   TOUCH_SENSOR_V1_DEFAULT_SAMPLE_CONFIG(5.0, TOUCH_VOLT_LIM_L_0V5, TOUCH_VOLT_LIM_H_1V7)

static const pad_t pads[PAD_COUNT] = {
    { .channel = 8, .led = 2 },         //GPIO33
    { .channel = 9, .led = 4 },         //GPIO32
};

#else

//ESP32-S2 and ESP32-S3: the channel has the same number as the GPIO and the reading goes up with the touch
#define PAD_DATA_TYPE   TOUCH_CHAN_DATA_TYPE_BENCHMARK
#define SAMPLE_CONFIG   TOUCH_SENSOR_V2_DEFAULT_SAMPLE_CONFIG(500, TOUCH_VOLT_LIM_L_0V5, TOUCH_VOLT_LIM_H_2V2)

static const pad_t pads[PAD_COUNT] = {
    { .channel = 6, .led = 21 },        //T6 contact
    { .channel = 7, .led = 33 },        //T7 contact
};

#endif

static const char *TAG = "TOUCH";

static touch_sensor_handle_t sensor;
static touch_channel_handle_t channels[PAD_COUNT];
static QueueHandle_t touch_queue;

//runs when a finger touches a pad: only sends the channel to the task
static bool on_touch(touch_sensor_handle_t sens_handle, const touch_active_event_data_t *event, void *user_ctx)
{
    BaseType_t high_task_wakeup = pdFALSE;
    int channel = event->chan_id;
    xQueueSendFromISR(touch_queue, &channel, &high_task_wakeup);
    return high_task_wakeup == pdTRUE;
}

static touch_channel_config_t channel_config(uint32_t threshold)
{
    touch_channel_config_t config = {
#if CONFIG_IDF_TARGET_ESP32
        .abs_active_thresh = { threshold },
        .group = TOUCH_CHAN_TRIG_GROUP_BOTH,
#else
        .active_thresh = { threshold },
#endif
        .charge_speed = TOUCH_CHARGE_SPEED_7,
        .init_charge_volt = TOUCH_INIT_CHARGE_VOLT_DEFAULT,
    };
    return config;
}

static uint32_t read_pad(int index, touch_chan_data_type_t type)
{
    uint32_t value[TOUCH_SAMPLE_CFG_NUM] = { 0 };
    ESP_ERROR_CHECK(touch_channel_read_data(channels[index], type, value));
    return value[0];
}

//reads the pads without a finger and uses the values to set the thresholds
static void calibrate(void)
{
    ESP_ERROR_CHECK(touch_sensor_enable(sensor));
    for (int i = 0; i < INITIAL_SCANS; i++)
    {
        ESP_ERROR_CHECK(touch_sensor_trigger_oneshot_scanning(sensor, 2000));
    }
    ESP_ERROR_CHECK(touch_sensor_disable(sensor));

    for (int i = 0; i < PAD_COUNT; i++)
    {
        uint32_t reading = read_pad(i, PAD_DATA_TYPE);
        uint32_t threshold = reading * CONFIG_TOUCH_THRESHOLD_PERCENT / 100;
#if CONFIG_IDF_TARGET_ESP32
        threshold = reading - threshold;        //in the ESP32, the threshold is an absolute value
#endif
        touch_channel_config_t config = channel_config(threshold);
        ESP_ERROR_CHECK(touch_sensor_reconfig_channel(channels[i], &config));
        ESP_LOGI(TAG, "Channel %d: without touch = %" PRIu32 ", threshold = %" PRIu32,
                 pads[i].channel, reading, threshold);
    }
}

static void touch_init(void)
{
    //1. controller
    touch_sensor_sample_config_t sample[TOUCH_SAMPLE_CFG_NUM] = { SAMPLE_CONFIG };
    touch_sensor_config_t config = TOUCH_SENSOR_DEFAULT_BASIC_CONFIG(TOUCH_SAMPLE_CFG_NUM, sample);
    ESP_ERROR_CHECK(touch_sensor_new_controller(&config, &sensor));

    //2. channels
    touch_channel_config_t channel = channel_config(1000);
    for (int i = 0; i < PAD_COUNT; i++)
    {
        ESP_ERROR_CHECK(touch_sensor_new_channel(sensor, pads[i].channel, &channel, &channels[i]));
    }

    //3. filter and thresholds
    touch_sensor_filter_config_t filter = TOUCH_SENSOR_DEFAULT_FILTER_CONFIG();
    ESP_ERROR_CHECK(touch_sensor_config_filter(sensor, &filter));
    calibrate();

    //4. callback and continuous reading
    touch_event_callbacks_t callbacks = {
        .on_active = on_touch,
    };
    ESP_ERROR_CHECK(touch_sensor_register_callbacks(sensor, &callbacks, NULL));
    ESP_ERROR_CHECK(touch_sensor_enable(sensor));
    ESP_ERROR_CHECK(touch_sensor_start_continuous_scanning(sensor));
}

void app_main(void)
{
    bool led_on[PAD_COUNT] = { false };
    int channel;

    touch_queue = xQueueCreate(10, sizeof(int));

    for (int i = 0; i < PAD_COUNT; i++)
    {
        gpio_reset_pin(pads[i].led);
        gpio_set_direction(pads[i].led, GPIO_MODE_OUTPUT);
    }

    ESP_LOGI(TAG, "Do not touch the pads during the calibration");
    vTaskDelay(pdMS_TO_TICKS(1000));
    touch_init();

    while (1)
    {
        if (xQueueReceive(touch_queue, &channel, pdMS_TO_TICKS(1000)))
        {
            for (int i = 0; i < PAD_COUNT; i++)
            {
                if (pads[i].channel == channel)
                {
                    led_on[i] = !led_on[i];
                    gpio_set_level(pads[i].led, led_on[i]);
                    ESP_LOGI(TAG, "Channel %d touched: LED GPIO%d %s", channel, pads[i].led, led_on[i] ? "ON" : "OFF");
                }
            }
        }
        else
        {
            //no touch in the last second: shows the readings, to help adjust the threshold
            ESP_LOGI(TAG, "Readings: %" PRIu32 " and %" PRIu32,
                     read_pad(0, TOUCH_CHAN_DATA_TYPE_SMOOTH), read_pad(1, TOUCH_CHAN_DATA_TYPE_SMOOTH));
        }
    }
}
