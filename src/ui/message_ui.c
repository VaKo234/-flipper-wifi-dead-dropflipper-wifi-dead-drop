#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/canvas.h>

typedef struct {
    View* view;
    // TODO: State
} MessageUIContext;

static void message_ui_draw_callback(Canvas* canvas, void* context) {
    (void)context;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 10, "WiFi Dead Drop");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 10, 25, "Messages:");
    canvas_draw_str(canvas, 10, 40, "No messages yet");
}

static bool message_ui_input_callback(InputEvent* event, void* context) {
    (void)event;
    (void)context;
    return false;
}

View* message_ui_view_alloc(void) {
    View* view = view_alloc();
    view_set_draw_callback(view, message_ui_draw_callback);
    view_set_input_callback(view, message_ui_input_callback);
    return view;
}
