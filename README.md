# WiFi Dead Drop - Flipper Zero App

🚀 **WiFi Dead Drop Multiboot Launcher** pro Flipper Zero

Jednoduché a silné nástroje pro WiFi bezpečnost, BLE rekognoskaci a bezpečné sdílení zpráv.

## 🎯 Funkce

- ✅ **WiFi Dead Drop** - Sdílení zpráv/souborů přes WiFi
- ✅ **WiFi Scanner** - Skenování dostupných WiFi sítí
- ✅ **BLE Reconnaissance** - Bluetooth Low Energy sken
- ✅ **QR Code Generator** - Generování QR kódů
- ✅ **Settings** - Konfigurace app

## 📋 Požadavky

- Flipper Zero s WiFi DevBoard (ESP32)
- Official Flipper Zero SDK
- GCC, CMake

## 🛠️ Instalace

```bash
# Clone repo
git clone https://github.com/VaKo234/-flipper-wifi-dead-dropflipper-wifi-dead-drop.git
cd -flipper-wifi-dead-dropflipper-wifi-dead-drop

# Build
ufbt build

# Flash na Flipper Zero
ufbt launch
```

## 📁 Struktura

```
.
├── src/
│   ├── main.c              # Entry point
│   ├── wifi_dead_drop.c    # WiFi logika
│   ├── menu.c              # Hlavní menu
│   ├── menu.h
│   └── ui/
│       ├── wifi_scanner_ui.c
│       ├── message_ui.c
│       └── settings_ui.c
├── lib/
│   └── http_server.c       # HTTP server
└── CMakeLists.txt
```

## 📖 Dokumentace

- [Flipper Zero SDK](https://developer.flipper.net/)
- [ESP32 Development](https://docs.espressif.com/)

## 📄 License

MIT

## 👤 Autor

VaKo234
