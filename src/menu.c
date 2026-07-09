#include "menu.h"
#include <furi.h>
#include <gui/gui.h>
#include <gui/modules/menu.h>

typedef enum {
    WiFiDeadDropSceneMenu,
    WiFiDeadDropSceneWiFiScanner,
    WiFiDeadDropSceneMessages,
    WiFiDeadDropSceneSettings,
    WiFiDeadDropSceneAbout,
} WiFiDeadDropScene;

static void wifi_dead_drop_menu_callback(void* context, uint32_t index) {
    (void)context;
    (void)index;
    // Menu callback - zpracování výběru
}

Menu* menu_alloc(void) {
    Menu* menu = menu_alloc();
    
    menu_add_item(menu, "WiFi Dead Drop", 0, wifi_dead_drop_menu_callback, (void*)WiFiDeadDropSceneMessages);
    menu_add_item(menu, "WiFi Scanner", 1, wifi_dead_drop_menu_callback, (void*)WiFiDeadDropSceneWiFiScanner);
    menu_add_item(menu, "BLE Scan", 2, wifi_dead_drop_menu_callback, NULL);
    menu_add_item(menu, "QR Code", 3, wifi_dead_drop_menu_callback, NULL);
    menu_add_item(menu, "Settings", 4, wifi_dead_drop_menu_callback, (void*)WiFiDeadDropSceneSettings);
    menu_add_item(menu, "About", 5, wifi_dead_drop_menu_callback, (void*)WiFiDeadDropSceneAbout);
    
    return menu;
}

void menu_free(Menu* menu) {
    menu_free(menu);
}

View* menu_get_view(Menu* menu) {
    return menu_get_view(menu);
}

const SceneManagerHandlers wifi_dead_drop_scene_config = {
    .on_enter_callback = NULL,
    .on_exit_callback = NULL,
    .on_event_callback = NULL,
};
