cmake_minimum_required(VERSION 3.22)

project(flipper_wifi_dead_drop C)

add_flipper_application(
    flipper_wifi_dead_drop
    ICON "icon.png"
    AUTHOR "VaKo234"
    VERSION "1.0.0"
    CATEGORY "Tools"
    CUSTOM_ICON
    SOURCES
        src/main.c
        src/menu.c
        src/wifi_dead_drop.c
        src/ui/wifi_scanner_ui.c
        src/ui/message_ui.c
        src/ui/settings_ui.c
        lib/http_server.c
)
