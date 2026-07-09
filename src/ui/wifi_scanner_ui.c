#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/canvas.h>

typedef struct {
    View* view;
    // TODO: State
} WiFiScannerContext;

static void wifi_scanner_draw_callback(Canvas* canvas, void* context) {
    (void)context;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 10, "WiFi Scanner");
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 10, 25, "Scanning...");
}

static bool wifi_scanner_input_callback(InputEvent* event, void* context) {
    (void)event;
    (void)context;
    return false;
}

View* wifi_scanner_view_alloc(void) {
    View* view = view_alloc();
    view_set_draw_callback(view, wifi_scanner_draw_callback);
    view_set_input_callback(view, wifi_scanner_input_callback);
    return view;
}
