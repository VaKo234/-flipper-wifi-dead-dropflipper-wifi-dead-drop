#include "include/views/messages_view.h"
#include <gui/view.h>
#include <gui/canvas.h>
#include <gui/modules/menu.h>

typedef struct {
    WiFiDeadDropApp* app;
    uint16_t scroll_offset;
} MessagesViewContext;

static void messages_draw_callback(Canvas* canvas, void* context) {
    MessagesViewContext* ctx = (MessagesViewContext*)context;
    WiFiDeadDropApp* app = ctx->app;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 2, 10, "Messages");
    
    // Draw status line
    canvas_set_font(canvas, FontSecondary);
    if (app->uart_connected) {
        canvas_draw_str(canvas, 2, 20, "Status: Connected");
    } else {
        canvas_draw_str(canvas, 2, 20, "Status: Disconnected");
    }
    
    // Draw messages
    uint8_t y = 32;
    for (uint32_t i = 0; i < app->message_count && y < 64; i++) {
        char line[128];
        snprintf(line, sizeof(line), "%s: %s", app->messages[i].sender, app->messages[i].message);
        
        // Truncate long messages
        if (strlen(line) > 20) {
            line[20] = '.';
            line[21] = '.';
            line[22] = '.';
            line[23] = '\0';
        }
        
        canvas_draw_str(canvas, 2, y, line);
        y += 10;
    }
    
    if (app->message_count == 0) {
        canvas_draw_str(canvas, 2, 32, "No messages yet");
    }
}

static bool messages_input_callback(InputEvent* event, void* context) {
    MessagesViewContext* ctx = (MessagesViewContext*)context;
    
    if (event->type == InputTypeShort) {
        if (event->key == InputKeyBack) {
            scene_manager_previous_scene(ctx->app->scene_manager);
            return true;
        } else if (event->key == InputKeyUp) {
            // Scroll up
            if (ctx->scroll_offset > 0) ctx->scroll_offset--;
            return true;
        } else if (event->key == InputKeyDown) {
            // Scroll down
            ctx->scroll_offset++;
            return true;
        } else if (event->key == InputKeyOk) {
            // Refresh messages
            uart_get_messages(ctx->app);
            return true;
        }
    }
    return false;
}

View* messages_view_alloc(WiFiDeadDropApp* app) {
    MessagesViewContext* ctx = malloc(sizeof(MessagesViewContext));
    ctx->app = app;
    ctx->scroll_offset = 0;
    
    View* view = view_alloc();
    view_set_draw_callback(view, messages_draw_callback);
    view_set_input_callback(view, messages_input_callback);
    view_set_context(view, ctx);
    
    return view;
}

void messages_view_free(View* view) {
    (void)view;
}
