#include "include/views/settings_view.h"
#include <gui/view.h>
#include <gui/canvas.h>
#include <gui/modules/menu.h>

typedef struct {
    WiFiDeadDropApp* app;
} SettingsViewContext;

static void settings_draw_callback(Canvas* canvas, void* context) {
    SettingsViewContext* ctx = (SettingsViewContext*)context;
    WiFiDeadDropApp* app = ctx->app;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 2, 10, "Settings");
    
    canvas_set_font(canvas, FontSecondary);
    char line[64];
    snprintf(line, sizeof(line), "Device: %s", app->device_name);
    canvas_draw_str(canvas, 2, 25, line);
    
    snprintf(line, sizeof(line), "Baud: %ld", app->uart_baudrate);
    canvas_draw_str(canvas, 2, 38, line);
    
    snprintf(line, sizeof(line), "Status: %s", app->uart_connected ? "OK" : "ERROR");
    canvas_draw_str(canvas, 2, 51, line);
}

static bool settings_input_callback(InputEvent* event, void* context) {
    SettingsViewContext* ctx = (SettingsViewContext*)context;
    
    if (event->type == InputTypeShort) {
        if (event->key == InputKeyBack) {
            scene_manager_previous_scene(ctx->app->scene_manager);
            return true;
        }
    }
    return false;
}

View* settings_view_alloc(WiFiDeadDropApp* app) {
    SettingsViewContext* ctx = malloc(sizeof(SettingsViewContext));
    ctx->app = app;
    
    View* view = view_alloc();
    view_set_draw_callback(view, settings_draw_callback);
    view_set_input_callback(view, settings_input_callback);
    view_set_context(view, ctx);
    
    return view;
}

void settings_view_free(View* view) {
    (void)view;
}
