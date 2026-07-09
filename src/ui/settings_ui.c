#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/canvas.h>

typedef struct {
    View* view;
    // TODO: State
} SettingsUIContext;

static void settings_ui_draw_callback(Canvas* canvas, void* context) {
    (void)context;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 10, "Settings");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 10, 25, "Port: 8080");
    canvas_draw_str(canvas, 10, 40, "SSID: WiFiDrop");
}

static bool settings_ui_input_callback(InputEvent* event, void* context) {
    (void)event;
    (void)context;
    return false;
}

View* settings_ui_view_alloc(void) {
    View* view = view_alloc();
    view_set_draw_callback(view, settings_ui_draw_callback);
    view_set_input_callback(view, settings_ui_input_callback);
    return view;
}
