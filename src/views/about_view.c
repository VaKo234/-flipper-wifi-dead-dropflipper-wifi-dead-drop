#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/canvas.h>

typedef struct {
    View* view;
} AboutViewContext;

static void about_draw_callback(Canvas* canvas, void* context) {
    (void)context;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 2, 10, "WiFi Dead Drop");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 2, 25, "Version: 1.0.0");
    canvas_draw_str(canvas, 2, 38, "Author: VaKo234");
    canvas_draw_str(canvas, 2, 51, "Press BACK to exit");
}

static bool about_input_callback(InputEvent* event, void* context) {
    (void)context;
    
    if (event->type == InputTypeShort && event->key == InputKeyBack) {
        return true;
    }
    return false;
}

View* about_view_alloc(void) {
    AboutViewContext* ctx = malloc(sizeof(AboutViewContext));
    
    View* view = view_alloc();
    view_set_draw_callback(view, about_draw_callback);
    view_set_input_callback(view, about_input_callback);
    view_set_context(view, ctx);
    
    return view;
}
