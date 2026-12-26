/******************************************************************************
* REST API
* This example shows how to read and control the board through HTTP and JSON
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
#include <stdio.h>
#include "driver/ledc.h"
#include "nvs_flash.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "cJSON.h"
#include "mdns.h"
#include "sdkconfig.h"
#include "wifi.h"

#define HOSTNAME        "esp32"         //http://esp32.local

#define LED_MODE        LEDC_LOW_SPEED_MODE
#define LED_CHANNEL     LEDC_CHANNEL_0
#define LED_RESOLUTION  LEDC_TIMER_10_BIT
#define LED_MAX_DUTY    ((1 << 10) - 1)

#define BODY_MAX_SIZE   64
#define LIGHT_ERROR     "Send {\"brightness\": 0 to 100}"

static const char *TAG = "REST API";

static int brightness = 0;

static void set_brightness(int percent)
{
    brightness = percent;
    ESP_ERROR_CHECK(ledc_set_duty(LED_MODE, LED_CHANNEL, percent * LED_MAX_DUTY / 100));
    ESP_ERROR_CHECK(ledc_update_duty(LED_MODE, LED_CHANNEL));
}

//GET /api/v1/info
static esp_err_t info_get_handler(httpd_req_t *req)
{
    char json[128];
    snprintf(json, sizeof(json), "{\"chip\": \"%s\", \"uptime_s\": %lld, \"free_heap\": %lu}",
             CONFIG_IDF_TARGET,
             (long long)(esp_timer_get_time() / 1000000),
             (unsigned long)esp_get_free_heap_size());

    httpd_resp_set_type(req, "application/json");
    return httpd_resp_sendstr(req, json);
}

//GET /api/v1/light
static esp_err_t light_get_handler(httpd_req_t *req)
{
    char json[32];
    snprintf(json, sizeof(json), "{\"brightness\": %d}", brightness);

    httpd_resp_set_type(req, "application/json");
    return httpd_resp_sendstr(req, json);
}

//PUT /api/v1/light
static esp_err_t light_put_handler(httpd_req_t *req)
{
    char body[BODY_MAX_SIZE + 1];
    size_t received = 0;

    if (req->content_len == 0 || req->content_len > BODY_MAX_SIZE)
    {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, LIGHT_ERROR);
    }

    //the body can arrive in parts
    while (received < req->content_len)
    {
        int count = httpd_req_recv(req, body + received, req->content_len - received);
        if (count <= 0)
        {
            return ESP_FAIL;                    //closes the connection
        }
        received += count;
    }
    body[received] = '\0';

    cJSON *json = cJSON_Parse(body);            //returns NULL if the JSON is invalid
    cJSON *item = cJSON_GetObjectItem(json, "brightness");
    int value = cJSON_IsNumber(item) ? item->valueint : -1;
    cJSON_Delete(json);

    if (value < 0 || value > 100)
    {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, LIGHT_ERROR);
    }

    set_brightness(value);
    ESP_LOGI(TAG, "Brightness: %d%%", value);
    return light_get_handler(req);              //answers with the new state
}

static void server_start(void)
{
    static const httpd_uri_t uris[] = {
        { .uri = "/api/v1/info",  .method = HTTP_GET, .handler = info_get_handler },
        { .uri = "/api/v1/light", .method = HTTP_GET, .handler = light_get_handler },
        { .uri = "/api/v1/light", .method = HTTP_PUT, .handler = light_put_handler },
    };

    httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    ESP_ERROR_CHECK(httpd_start(&server, &config));
    for (int i = 0; i < sizeof(uris) / sizeof(uris[0]); i++)
    {
        ESP_ERROR_CHECK(httpd_register_uri_handler(server, &uris[i]));
    }
}

static void mdns_start(void)
{
    ESP_ERROR_CHECK(mdns_init());
    ESP_ERROR_CHECK(mdns_hostname_set(HOSTNAME));
    ESP_ERROR_CHECK(mdns_service_add(NULL, "_http", "_tcp", 80, NULL, 0));
}

static void led_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LED_MODE,
        .duty_resolution = LED_RESOLUTION,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    ledc_channel_config_t channel = {
        .gpio_num = CONFIG_LED_GPIO,
        .speed_mode = LED_MODE,
        .channel = LED_CHANNEL,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel));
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

    led_init();
    wifi_connect();
    mdns_start();
    server_start();
    ESP_LOGI(TAG, "Open http://" HOSTNAME ".local/api/v1/info");
}
