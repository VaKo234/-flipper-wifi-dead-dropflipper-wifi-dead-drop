#pragma once

#include "app.h"
#include <gui/view.h>

View* messages_view_alloc(WiFiDeadDropApp* app);
void messages_view_free(View* view);
void messages_view_update(View* view);
