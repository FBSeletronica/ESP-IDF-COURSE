
#include <stdio.h>
#include "esp_log.h"

#include "lib.h"

static const char *TAG = "Logging Library";

void ler_sensor(){
    //simulates a sensor failure

    ESP_LOGE(__func__,"ERRO NO SENSOR");
}


void app_main(void)
{
    ESP_LOGI(TAG, "Inicio do Programa\n");

    printf("\n LOG Level para Default = INFO\n");
    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Shown
    ESP_LOGI(TAG, "Informação");// Shown
    ESP_LOGD(TAG, "Debug");     // Not shown
    ESP_LOGV(TAG, "Verbose");   // Not shown   

    printf("\n LOG Level para Erro\n");
    esp_log_level_set(TAG, ESP_LOG_ERROR);

    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Not shown
    ESP_LOGI(TAG, "Informação");// Not shown
    ESP_LOGD(TAG, "Debug");     // Not shown
    ESP_LOGV(TAG, "Verbose");   // Not shown

    printf("\n LOG Level para Warning\n");
    esp_log_level_set(TAG, ESP_LOG_WARN);

    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Shown
    ESP_LOGI(TAG, "Informação");// Not shown
    ESP_LOGD(TAG, "Debug");     // Not shown
    ESP_LOGV(TAG, "Verbose");   // Not shown

    printf("\n LOG Level para Info\n");
    esp_log_level_set(TAG, ESP_LOG_INFO);

    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Shown
    ESP_LOGI(TAG, "Informação");// Shown
    ESP_LOGD(TAG, "Debug");     // Not shown
    ESP_LOGV(TAG, "Verbose");   // Not shown

    printf("\n LOG Level para Debug\n");
    esp_log_level_set(TAG, ESP_LOG_DEBUG);

    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Shown
    ESP_LOGI(TAG, "Informação");// Shown
    ESP_LOGD(TAG, "Debug");     // Shown
    ESP_LOGV(TAG, "Verbose");   // Not shown

    printf("\n LOG Level para Verbose\n");
    esp_log_level_set(TAG, ESP_LOG_VERBOSE);

    ESP_LOGE(TAG, "Erro...");   // Shown
    ESP_LOGW(TAG, "Warning");   // Shown
    ESP_LOGI(TAG, "Informação");// Shown
    ESP_LOGD(TAG, "Debug");     // Shown
    ESP_LOGV(TAG, "Verbose");   // Shown

    printf("\n LOG Level para None\n");
    esp_log_level_set(TAG, ESP_LOG_NONE);

    ESP_LOGE(TAG, "Erro...");   // Not shown
    ESP_LOGW(TAG, "Warning");   // Not shown
    ESP_LOGI(TAG, "Informação");// Not shown
    ESP_LOGD(TAG, "Debug");     // Not shown
    ESP_LOGV(TAG, "Verbose");   // Not shown 

    ler_sensor();
    foo();
    bar();
}

