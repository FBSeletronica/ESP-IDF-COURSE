/******************************************************************************
* SNTP Clock
* This example shows how to get the time from the internet and use the local time zone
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
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_netif_sntp.h"
#include "sdkconfig.h"
#include "wifi.h"

static const char *TAG = "SNTP";

//called each time the clock is adjusted
static void time_sync_callback(struct timeval *tv)
{
    ESP_LOGI(TAG, "Clock synchronized");
}

static void sntp_start(void)
{
    esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG(CONFIG_NTP_SERVER);
    config.sync_cb = time_sync_callback;
    ESP_ERROR_CHECK(esp_netif_sntp_init(&config));

    //without this wait, the first readings would show 1970
    while (esp_netif_sntp_sync_wait(pdMS_TO_TICKS(5000)) == ESP_ERR_TIMEOUT)
    {
        ESP_LOGW(TAG, "Waiting for the NTP server");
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

    //the clock always counts in UTC. The time zone is used only to show the local time
    setenv("TZ", CONFIG_TIME_ZONE, 1);
    tzset();

    wifi_connect();
    sntp_start();

    while (1)
    {
        time_t now = time(NULL);
        struct tm local;
        char text[32];

        localtime_r(&now, &local);
        strftime(text, sizeof(text), "%d/%m/%Y %H:%M:%S", &local);
        ESP_LOGI(TAG, "%s (timestamp: %lld)", text, (long long)now);

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
