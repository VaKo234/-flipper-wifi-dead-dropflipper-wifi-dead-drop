#include "include/views/write_view.h"
#include <gui/view.h>
#include <gui/canvas.h>
#include <gui/modules/text_input.h>

typedef struct {
    WiFiDeadDropApp* app;
    TextInput* text_input;
    char message[MAX_MESSAGE_LENGTH];
} WriteViewContext;

static void write_text_input_callback(void* context) {
    WriteViewContext* ctx = (WriteViewContext*)context;
    
    // Send message via UART
    uart_send_message(ctx->app, ctx->message);
    
    // Show confirmation
    notification_message(ctx->app->notifications, &sequence_success);
    
    // Go back to menu
    scene_manager_previous_scene(ctx->app->scene_manager);
}

static void write_draw_callback(Canvas* canvas, void* context) {
    (void)context;
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 10, "Write Message");
}

static bool write_input_callback(InputEvent* event, void* context) {
    WriteViewContext* ctx = (WriteViewContext*)context;
    
    if (event->type == InputTypeShort) {
        if (event->key == InputKeyBack) {
            scene_manager_previous_scene(ctx->app->scene_manager);
            return true;
        }
    }
    return false;
}

View* write_view_alloc(WiFiDeadDropApp* app) {
    WriteViewContext* ctx = malloc(sizeof(WriteViewContext));
    ctx->app = app;
    memset(ctx->message, 0, sizeof(ctx->message));
    
    ctx->text_input = text_input_alloc();
    text_input_set_header_text(ctx->text_input, "Your message:");
    text_input_set_result_callback(ctx->text_input, write_text_input_callback, ctx, ctx->message, MAX_MESSAGE_LENGTH, true);
    
    View* view = view_alloc();
    view_set_draw_callback(view, write_draw_callback);
    view_set_input_callback(view, write_input_callback);
    view_set_context(view, ctx);
    
    return view;
}

void write_view_free(View* view) {
    (void)view;
}
