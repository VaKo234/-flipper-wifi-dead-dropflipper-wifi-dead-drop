#pragma once

#include "app.h"

// UART functions
void uart_init(WiFiDeadDropApp* app);
void uart_deinit(WiFiDeadDropApp* app);
bool uart_send_json(const char* json);
bool uart_get_messages(WiFiDeadDropApp* app);
bool uart_send_message(WiFiDeadDropApp* app, const char* message);
