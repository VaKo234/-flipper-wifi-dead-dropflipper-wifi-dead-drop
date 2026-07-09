#pragma once

#include "app.h"
#include <gui/view.h>

View* write_view_alloc(WiFiDeadDropApp* app);
void write_view_free(View* view);
