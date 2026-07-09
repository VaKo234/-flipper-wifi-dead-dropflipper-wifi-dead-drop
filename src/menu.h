#pragma once

#include <gui/modules/menu.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>

typedef struct {
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
} MenuContext;

Menu* menu_alloc(void);
void menu_free(Menu* menu);
View* menu_get_view(Menu* menu);

// Scene configuration
extern const SceneManagerHandlers wifi_dead_drop_scene_config;
