#ifndef WIFI_H
#define WIFI_H

//connects to the network set in menuconfig and waits for the IP address.
//If the connection is lost, it tries again until it works
void wifi_connect(void);

#endif // WIFI_H
