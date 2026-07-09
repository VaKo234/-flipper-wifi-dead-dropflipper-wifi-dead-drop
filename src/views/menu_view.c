#include "include/views/menu_view.h"
#include <gui/modules/menu.h>
#include <gui/view.h>

typedef struct {
    WiFiDeadDropApp* app;
    Menu* menu;
} MenuViewContext;

static void menu_callback(void* context, uint32_t index) {
    MenuViewContext* ctx = (MenuViewContext*)context;
    
    switch (index) {
        case 0: // Messages
            scene_manager_next_scene(ctx->app->scene_manager, WiFiDeadDropSceneMessages);
            uart_get_messages(ctx->app);
            break;
        case 1: // Write Message
            scene_manager_next_scene(ctx->app->scene_manager, WiFiDeadDropSceneWrite);
            break;
        case 2: // Settings
            scene_manager_next_scene(ctx->app->scene_manager, WiFiDeadDropSceneSettings);
            break;
        case 3: // About
            scene_manager_next_scene(ctx->app->scene_manager, WiFiDeadDropSceneAbout);
            break;
        default:
            break;
    }
}

View* menu_view_alloc(WiFiDeadDropApp* app) {
    MenuViewContext* ctx = malloc(sizeof(MenuViewContext));
    ctx->app = app;
    
    ctx->menu = menu_alloc();
    menu_add_item(ctx->menu, "Messages", 0, menu_callback, ctx);
    menu_add_item(ctx->menu, "Write", 1, menu_callback, ctx);
    menu_add_item(ctx->menu, "Settings", 2, menu_callback, ctx);
    menu_add_item(ctx->menu, "About", 3, menu_callback, ctx);
    
    return menu_get_view(ctx->menu);
}

void menu_view_free(View* view) {
    // Cleanup handled by view dispatcher
    (void)view;
}
