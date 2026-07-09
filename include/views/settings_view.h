#pragma once

#include "app.h"
#include <gui/view.h>

View* settings_view_alloc(WiFiDeadDropApp* app);
void settings_view_free(View* view);
