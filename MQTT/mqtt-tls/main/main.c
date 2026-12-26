/******************************************************************************
* MQTT with TLS
* This example shows how to verify the broker and encrypt the messages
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
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "mqtt_client.h"
#include "sdkconfig.h"
#include "wifi.h"

#define TOPIC_UPTIME    CONFIG_BASE_TOPIC "/uptime"

static const char *TAG = "MQTT TLS";

static volatile bool connected = false;

static void mqtt_event_handler(void *arg, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;

    switch ((esp_mqtt_event_id_t)event_id)
    {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "Connected: the certificate of the broker is valid");
        connected = true;
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGW(TAG, "Disconnected");
        connected = false;
        break;
    case MQTT_EVENT_ERROR:
        if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT)
        {
            ESP_LOGE(TAG, "Connection error: %s, TLS code: 0x%x",
                     esp_err_to_name(event->error_handle->esp_tls_last_esp_err),
                     event->error_handle->esp_tls_stack_err);
        }
        break;
    default:
        break;
    }
}

void app_main(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    wifi_connect();

    esp_mqtt_client_config_t config = {
        .broker.address.uri = CONFIG_BROKER_URL,
        //checks the broker with the certificate authorities included in ESP-IDF
        .broker.verification.crt_bundle_attach = esp_crt_bundle_attach,
    };
    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&config);
    ESP_ERROR_CHECK(esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL));
    ESP_ERROR_CHECK(esp_mqtt_client_start(client));

    while (1)
    {
        if (connected)
        {
            char message[24];
            snprintf(message, sizeof(message), "%lld", (long long)(esp_timer_get_time() / 1000000));
            esp_mqtt_client_publish(client, TOPIC_UPTIME, message, 0, 1, 0);
            ESP_LOGI(TAG, "%s: %s", TOPIC_UPTIME, message);
        }
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
