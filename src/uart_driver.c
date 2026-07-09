#include "include/uart_driver.h"
#include <furi_hal_uart.h>
#include <furi_hal_gpio.h>
#include <furi.h>
#include <cJSON.h>

#define UART_CH FuriHalUartIdUSART1
static FuriThread* uart_thread = NULL;
static WiFiDeadDropApp* app_ptr = NULL;
static volatile bool uart_running = false;

static int32_t uart_worker(void* context) {
    (void)context;
    WiFiDeadDropApp* app = app_ptr;
    
    uint8_t data[UART_BUFFER_SIZE];
    size_t len = 0;
    
    while (uart_running) {
        if (furi_hal_uart_is_tx_busy(UART_CH)) {
            furi_delay_ms(1);
            continue;
        }
        
        len = furi_hal_uart_rx_available(UART_CH);
        if (len > 0) {
            for (size_t i = 0; i < len; i++) {
                uint8_t byte = furi_hal_uart_read(UART_CH);
                furi_stream_buffer_send(app->uart_rx_buffer, &byte, 1, 0);
            }
        }
        
        furi_delay_ms(10);
    }
    
    return 0;
}

void uart_init(WiFiDeadDropApp* app) {
    app_ptr = app;
    
    furi_hal_uart_init(UART_CH, 115200);
    furi_hal_uart_set_irq_cb(UART_CH, NULL);
    
    uart_running = true;
    uart_thread = furi_thread_alloc();
    furi_thread_set_name(uart_thread, "WiFiDrop UART");
    furi_thread_set_stack_size(uart_thread, 1024);
    furi_thread_set_callback(uart_thread, uart_worker);
    furi_thread_start(uart_thread);
    
    app->uart_connected = true;
}

void uart_deinit(WiFiDeadDropApp* app) {
    (void)app;
    uart_running = false;
    
    if (uart_thread) {
        furi_thread_join(uart_thread);
        furi_thread_free(uart_thread);
        uart_thread = NULL;
    }
    
    furi_hal_uart_deinit(UART_CH);
}

bool uart_send_json(const char* json) {
    if (!json) return false;
    
    size_t len = strlen(json);
    for (size_t i = 0; i < len; i++) {
        furi_hal_uart_tx(UART_CH, (uint8_t)json[i]);
    }
    furi_hal_uart_tx(UART_CH, '\n');
    
    return true;
}

bool uart_send_message(WiFiDeadDropApp* app, const char* message) {
    if (!message || !app) return false;
    
    // Create JSON: {"cmd":"send_msg","sender":"Flipper","message":"..."}
    cJSON* root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "cmd", "send_msg");
    cJSON_AddStringToObject(root, "sender", app->device_name);
    cJSON_AddStringToObject(root, "message", message);
    
    char* json_str = cJSON_Print(root);
    bool result = uart_send_json(json_str);
    
    free(json_str);
    cJSON_Delete(root);
    
    return result;
}

bool uart_get_messages(WiFiDeadDropApp* app) {
    if (!app) return false;
    
    // Create JSON: {"cmd":"get_msgs"}
    cJSON* root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "cmd", "get_msgs");
    
    char* json_str = cJSON_Print(root);
    bool result = uart_send_json(json_str);
    
    free(json_str);
    cJSON_Delete(root);
    
    return result;
}
