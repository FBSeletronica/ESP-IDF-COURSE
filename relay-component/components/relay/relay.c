/*
This is a simple component that shows how to use components on the ESP32.

This component controls relays in a more abstract way.

Autor: Fábio Souza
Data: 28/06/2023

* This example code Creative Commons Attribution 4.0 International License.
* When using the code, you must keep the above copyright notice,
* this list of conditions and the following disclaimer in the source code.
* (http://creativecommons.org/licenses/by/4.0/)

* This code is for teaching purposes only.
* No warranty of any kind is provided.
*/

#include <stdio.h>
#include "relay.h"
#include "driver/gpio.h"

// Initializes the relay component
void relay_init(Relay *relay, int pin) {
    relay->pin = pin;
    relay->state = 0;
    gpio_set_direction(relay->pin, GPIO_MODE_OUTPUT);
    gpio_set_level(relay->pin, relay->state);
}

// Turns on the relay
void relay_turn_on(Relay *relay) {
    relay->state = 1;
    gpio_set_level(relay->pin, relay->state);
}

// Turns off the relay
void relay_turn_off(Relay *relay) {
    relay->state = 0;
    gpio_set_level(relay->pin, relay->state);
}

//
int relay_get_status(Relay *relay) {
    return relay->state;
}