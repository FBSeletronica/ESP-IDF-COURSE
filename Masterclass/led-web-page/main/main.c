/******************************************************************************
* LED WEB PAGE
* This example creates a Wi-Fi network and a web page to control an LED
*
* This code is part of the free course "Masterclass ESP32" by Fábio Souza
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
#include <string.h>
#include "driver/gpio.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include "sdkconfig.h"

static const char *TAG = "LED WEB PAGE";

//index.html is stored in the firmware (see EMBED_TXTFILES in CMakeLists.txt)
extern const char index_html[] asm("_binary_index_html_start");

static bool led_is_on = false;

/* ---------- LED ---------- */

static void led_set(bool on)
{
    led_is_on = on;
    gpio_set_level(CONFIG_LED_GPIO, on);
    ESP_LOGI(TAG, "LED %s", on ? "on" : "off");
}

static void led_init(void)
{
    gpio_reset_pin(CONFIG_LED_GPIO);
    gpio_set_direction(CONFIG_LED_GPIO, GPIO_MODE_OUTPUT);
    led_set(false);
}

/* ---------- Wi-Fi ---------- */

//creates a Wi-Fi network: the board is the access point (AP)
static void wifi_start(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_ap();         //the board address is 192.168.4.1

    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));

    wifi_config_t config = {
        .ap = {
            .channel = 1,
            .max_connection = 4,
            .authmode = WIFI_AUTH_WPA2_PSK,
        },
    };
    strlcpy((char *)config.ap.ssid, CONFIG_AP_SSID, sizeof(config.ap.ssid));
    strlcpy((char *)config.ap.password, CONFIG_AP_PASSWORD, sizeof(config.ap.password));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &config));
    ESP_ERROR_CHECK(esp_wifi_start());
}

/* ---------- Web server ---------- */

//GET /  -> sends the page
static esp_err_t page_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_sendstr(req, index_html);
}

//GET /led  -> answers "on" or "off"
static esp_err_t led_state_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, led_is_on ? "on" : "off");
}

//POST /led/on
static esp_err_t led_on_handler(httpd_req_t *req)
{
    led_set(true);
    return led_state_handler(req);
}

//POST /led/off
static esp_err_t led_off_handler(httpd_req_t *req)
{
    led_set(false);
    return led_state_handler(req);
}

static void server_start(void)
{
    static const httpd_uri_t uris[] = {
        { .uri = "/",        .method = HTTP_GET,  .handler = page_handler },
        { .uri = "/led",     .method = HTTP_GET,  .handler = led_state_handler },
        { .uri = "/led/on",  .method = HTTP_POST, .handler = led_on_handler },
        { .uri = "/led/off", .method = HTTP_POST, .handler = led_off_handler },
    };

    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.lru_purge_enable = true;             //closes the oldest connection when there is no room for a new one
    ESP_ERROR_CHECK(httpd_start(&server, &config));

    for (int i = 0; i < sizeof(uris) / sizeof(uris[0]); i++)
    {
        ESP_ERROR_CHECK(httpd_register_uri_handler(server, &uris[i]));
    }
}

void app_main(void)
{
    //the Wi-Fi driver uses the NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    led_init();
    wifi_start();
    server_start();

    ESP_LOGI(TAG, "1. Connect your phone to the network \"%s\"", CONFIG_AP_SSID);
    ESP_LOGI(TAG, "2. Open http://192.168.4.1");
}
