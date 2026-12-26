/******************************************************************************
* Wi-Fi Provisioning
* This example shows how to set the Wi-Fi network with a phone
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
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "network_provisioning/manager.h"
#include "network_provisioning/scheme_softap.h"
#include "qrcode.h"
#include "sdkconfig.h"

#if CONFIG_IDF_TARGET_ESP32C3 || CONFIG_IDF_TARGET_ESP32C6
#define BOOT_BUTTON     9
#else
#define BOOT_BUTTON     0
#endif

#define RESET_TIME_MS   3000
#define BUTTON_POLL_MS  100
#define CONNECTED_BIT   BIT0

static const char *TAG = "PROVISIONING";

static EventGroupHandle_t wifi_events;

//connects and reconnects, after the network is known
static void wifi_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (id == WIFI_EVENT_STA_START)
    {
        esp_wifi_connect();
    }
    else if (id == WIFI_EVENT_STA_DISCONNECTED)
    {
        xEventGroupClearBits(wifi_events, CONNECTED_BIT);
        ESP_LOGW(TAG, "Disconnected. Trying again");
        esp_wifi_connect();
    }
}

static void ip_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    ip_event_got_ip_t *event = data;
    ESP_LOGI(TAG, "IP address: " IPSTR, IP2STR(&event->ip_info.ip));
    xEventGroupSetBits(wifi_events, CONNECTED_BIT);
}

static void prov_event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    switch (id)
    {
    case NETWORK_PROV_WIFI_CRED_RECV:
        ESP_LOGI(TAG, "Network received: %.32s", (const char *)((wifi_sta_config_t *)data)->ssid);
        break;
    case NETWORK_PROV_WIFI_CRED_FAIL:
        ESP_LOGE(TAG, "It was not possible to connect. Check the password and try again in the app");
        network_prov_mgr_reset_wifi_sm_state_on_failure();
        break;
    case NETWORK_PROV_WIFI_CRED_SUCCESS:
        ESP_LOGI(TAG, "Network saved");
        break;
    case NETWORK_PROV_END:
        network_prov_mgr_deinit();
        //from now on, the application takes care of the connection
        ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event_handler, NULL));
        break;
    default:
        break;
    }
}

static void show_qrcode(const char *name)
{
    char payload[150];
    snprintf(payload, sizeof(payload),
             "{\"ver\":\"v1\",\"name\":\"%s\",\"pop\":\"%s\",\"transport\":\"softap\"}", name, CONFIG_PROV_POP);

    esp_qrcode_config_t config = ESP_QRCODE_CONFIG_DEFAULT();
    esp_qrcode_generate(&config, payload);
    ESP_LOGI(TAG, "If the QR code is not visible, open:\n"
             "https://espressif.github.io/esp-jumpstart/qrcode.html?data=%s", payload);
}

static void wifi_start(void)
{
    network_prov_mgr_config_t config = {
        .scheme = network_prov_scheme_softap,
        .scheme_event_handler = NETWORK_PROV_EVENT_HANDLER_NONE,
    };
    ESP_ERROR_CHECK(network_prov_mgr_init(config));

    bool provisioned = false;
    ESP_ERROR_CHECK(network_prov_mgr_is_wifi_provisioned(&provisioned));

    if (provisioned)
    {
        ESP_LOGI(TAG, "Using the saved network");
        network_prov_mgr_deinit();
        ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event_handler, NULL));
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());
        return;
    }

    //name of the network created by the board, different for each one
    uint8_t mac[6];
    char name[12];
    ESP_ERROR_CHECK(esp_wifi_get_mac(WIFI_IF_STA, mac));
    snprintf(name, sizeof(name), "PROV_%02X%02X%02X", mac[3], mac[4], mac[5]);

    ESP_LOGI(TAG, "Starting provisioning in the network %s", name);
    ESP_ERROR_CHECK(network_prov_mgr_start_provisioning(NETWORK_PROV_SECURITY_1, CONFIG_PROV_POP, name, NULL));
    show_qrcode(name);
}

//erases the saved network when BOOT is held
static void reset_button_task(void *arg)
{
    int pressed_ms = 0;

    gpio_reset_pin(BOOT_BUTTON);
    gpio_set_direction(BOOT_BUTTON, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOOT_BUTTON, GPIO_PULLUP_ONLY);

    while (1)
    {
        pressed_ms = gpio_get_level(BOOT_BUTTON) == 0 ? pressed_ms + BUTTON_POLL_MS : 0;
        if (pressed_ms >= RESET_TIME_MS)
        {
            ESP_LOGW(TAG, "Erasing the saved network. Release the button");
            while (gpio_get_level(BOOT_BUTTON) == 0)
            {
                vTaskDelay(pdMS_TO_TICKS(BUTTON_POLL_MS));
            }
            esp_wifi_restore();
            esp_restart();
        }
        vTaskDelay(pdMS_TO_TICKS(BUTTON_POLL_MS));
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

    wifi_events = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(NETWORK_PROV_EVENT, ESP_EVENT_ANY_ID, prov_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, ip_event_handler, NULL));

    xTaskCreate(reset_button_task, "reset_button", 3072, NULL, 5, NULL);
    wifi_start();

    while (1)
    {
        xEventGroupWaitBits(wifi_events, CONNECTED_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
        ESP_LOGI(TAG, "Connected: the application runs here");
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
