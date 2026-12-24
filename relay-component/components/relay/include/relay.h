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


#ifndef RELAY_H
#define RELAY_H

// Structure that stores the data of the relay
typedef struct {
    int pin;        // Relay pin
    int state;      // Relay state (on or off)
} Relay;

// Initializes the relay component
void relay_init(Relay *relay, int pin);

// Turns on the relay
void relay_turn_on(Relay *relay);

// Turns off the relay
void relay_turn_off(Relay *relay);

// Gets the relay state
int relay_get_status(Relay *relay);

#endif
