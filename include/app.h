#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/menu.h>
#include <gui/modules/text_input.h>
#include <gui/modules/widget.h>
#include <gui/modules/popup.h>
#include <notification/notification_messages.h>

#define UART_BUFFER_SIZE 1024
#define MAX_MESSAGE_LENGTH 256
#define MAX_MESSAGES_DISPLAY 10

typedef struct {
    char sender[32];
    char message[MAX_MESSAGE_LENGTH];
    uint32_t timestamp;
    char device_type[16];
} WiFiMessage;

typedef struct {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    FuriThread* uart_thread;
    FuriStreamBuffer* uart_rx_buffer;
    
    // Message storage
    WiFiMessage messages[MAX_MESSAGES_DISPLAY];
    uint32_t message_count;
    char current_message[MAX_MESSAGE_LENGTH];
    char device_name[32];
    
    // Settings
    uint32_t uart_baudrate;
    bool uart_connected;
} WiFiDeadDropApp;

typedef enum {
    WiFiDeadDropSceneMenu,
    WiFiDeadDropSceneMessages,
    WiFiDeadDropSceneWrite,
    WiFiDeadDropSceneSettings,
    WiFiDeadDropSceneAbout,
} WiFiDeadDropScene;
