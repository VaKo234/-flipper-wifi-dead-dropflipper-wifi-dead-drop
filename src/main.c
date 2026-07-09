#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/menu.h>
#include <notification/notification_messages.h>

#include "include/app.h"
#include "include/uart_driver.h"
#include "include/views/menu_view.h"
#include "include/views/messages_view.h"
#include "include/views/write_view.h"
#include "include/views/settings_view.h"

static WiFiDeadDropApp* app_alloc(void) {
    WiFiDeadDropApp* app = malloc(sizeof(WiFiDeadDropApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&wifi_dead_drop_scene_config, (void*)app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    
    // Initialize settings
    strcpy(app->device_name, "Flipper");
    app->uart_baudrate = 115200;
    app->uart_connected = false;
    app->message_count = 0;
    
    // Create stream buffer for UART
    app->uart_rx_buffer = furi_stream_buffer_alloc(UART_BUFFER_SIZE, 1);
    
    return app;
}

static void app_free(WiFiDeadDropApp* app) {
    uart_deinit(app);
    
    view_dispatcher_remove_view(app->view_dispatcher, WiFiDeadDropSceneMenu);
    view_dispatcher_remove_view(app->view_dispatcher, WiFiDeadDropSceneMessages);
    view_dispatcher_remove_view(app->view_dispatcher, WiFiDeadDropSceneWrite);
    view_dispatcher_remove_view(app->view_dispatcher, WiFiDeadDropSceneSettings);
    
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    
    furi_stream_buffer_free(app->uart_rx_buffer);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t wifi_dead_drop_app(void* p) {
    (void)p;
    
    WiFiDeadDropApp* app = app_alloc();
    
    // Initialize UART
    uart_init(app);
    
    // Add views
    view_dispatcher_add_view(app->view_dispatcher, WiFiDeadDropSceneMenu, menu_view_alloc(app));
    view_dispatcher_add_view(app->view_dispatcher, WiFiDeadDropSceneMessages, messages_view_alloc(app));
    view_dispatcher_add_view(app->view_dispatcher, WiFiDeadDropSceneWrite, write_view_alloc(app));
    view_dispatcher_add_view(app->view_dispatcher, WiFiDeadDropSceneSettings, settings_view_alloc(app));
    
    // Switch to menu
    view_dispatcher_switch_to_view(app->view_dispatcher, WiFiDeadDropSceneMenu);
    
    view_dispatcher_run(app->view_dispatcher);
    
    app_free(app);
    
    return 0;
}
