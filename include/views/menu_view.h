#pragma once

#include "app.h"
#include <gui/view.h>

View* menu_view_alloc(WiFiDeadDropApp* app);
void menu_view_free(View* view);
