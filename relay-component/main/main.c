/******************************************************************************
* Relay component
* This example shows how to create a new component and use it in a project.
* This code is part of the course "Programe o ESP32 com ESP-IDF 5" by Fábio Souza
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
// FreeRTOS libraries
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
// Relay library
#include "relay.h"

// Relay pins
#define RELAY1_PIN 21   //GPIO21
#define RELAY2_PIN 33   //GPIO33

void app_main(void)
{
    // Relay variables
    Relay relay1, relay2;

    // Initialize the relays
    relay_init(&relay1, RELAY1_PIN);    // Initialize relay 1
    relay_init(&relay2, RELAY2_PIN);    // Initialize relay 2

    while(1){
        relay_turn_on(&relay1);                                         // Turn on relay 1
        printf("Status do relé 1: %d\n", relay_get_status(&relay1));    // Print the state of relay 1
        relay_turn_off(&relay2);                                        // Turn off relay 2
        printf("Status do relé 2: %d\n", relay_get_status(&relay2));    // Print the state of relay 2
        vTaskDelay(5000 / portTICK_PERIOD_MS);                          // Aguarda 5 segundos
        relay_turn_off(&relay1);                                        // Turn off relay 1
        printf("Status do relé 1: %d\n", relay_get_status(&relay1));    // Print the state of relay 1
        relay_turn_on(&relay2);                                         // Turn on relay 2
        printf("Status do relé 2: %d\n", relay_get_status(&relay2));    // Print the state of relay 2
        vTaskDelay(5000 / portTICK_PERIOD_MS);                          // Aguarda 5 segundos
    }   
}
