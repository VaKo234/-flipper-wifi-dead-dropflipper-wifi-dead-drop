#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/menu.h>
#include <gui/modules/text_input.h>
#include <gui/modules/widget.h>
#include <gui/modules/popup.h>
#include <notification/notification_messages.h>

#include "menu.h"
#include "wifi_dead_drop.h"

typedef struct {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    Menu* menu;
    NotificationApp* notifications;
} WiFiDeadDropApp;

static WiFiDeadDropApp* app_alloc(void) {
    WiFiDeadDropApp* app = malloc(sizeof(WiFiDeadDropApp));
    
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    app->view_dispatcher = view_dispatcher_alloc();
    app->scene_manager = scene_manager_alloc(&wifi_dead_drop_scene_config, (void*)app);
    
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    
    app->menu = menu_alloc();
    
    return app;
}

static void app_free(WiFiDeadDropApp* app) {
    view_dispatcher_remove_view(app->view_dispatcher, 0);
    view_dispatcher_free(app->view_dispatcher);
    scene_manager_free(app->scene_manager);
    menu_free(app->menu);
    
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

int32_t wifi_dead_drop_app(void* p) {
    (void)p;
    
    WiFiDeadDropApp* app = app_alloc();
    
    // Vytvoření hlavního menu
    menu_callback_t menu_callback = menu_get_callback(app->menu);
    view_dispatcher_add_view(app->view_dispatcher, 0, menu_get_view(app->menu));
    view_dispatcher_switch_to_view(app->view_dispatcher, 0);
    
    view_dispatcher_run(app->view_dispatcher);
    
    app_free(app);
    
    return 0;
}
