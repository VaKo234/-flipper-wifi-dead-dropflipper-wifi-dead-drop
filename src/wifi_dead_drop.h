#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    char ssid[33];
    int8_t rssi;
    uint8_t channel;
    bool is_open;
} WiFiNetwork;

typedef struct {
    char from[20];
    char message[256];
    uint32_t timestamp;
} WiFiMessage;

bool wifi_dead_drop_init(void);
void wifi_dead_drop_deinit(void);
bool wifi_dead_drop_start_server(uint16_t port);
void wifi_dead_drop_stop_server(void);
bool wifi_dead_drop_send_message(const char* message);
bool wifi_dead_drop_get_messages(WiFiMessage* messages, uint32_t* count);
