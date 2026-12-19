#pragma once

#ifndef configs_h

  #define configs_h

  #define POLISH_POTATO

  //#define DEVELOPER

  // Developer-only escape hatch for unsigned or mismatched SD update images.
  // Production builds must remain fail-closed.
  //#define ALLOW_UNVERIFIED_SD_UPDATE

  //// BOARD TARGETS
  //#define MARAUDER_M5STICKC
  //#define MARAUDER_M5STICKCP2
  //#define MARAUDER_M5STACK_CORE2_AWS
  //#define MARAUDER_MINI
  //#define MARAUDER_V4
  //#define MARAUDER_V6
  //#define MARAUDER_V6_1
  //#define MARAUDER_V7
  //#define MARAUDER_V7_1
  //#define MARAUDER_KIT
  //#define GENERIC_ESP32
  //#define MARAUDER_FLIPPER
  //#define MARAUDER_MULTIBOARD_S3
  //#define ESP32_LDDB
  //#define MARAUDER_DEV_BOARD_PRO
  //#define XIAO_ESP32_S3
  //#define XIAO_ESP32_C5
  //#define MARAUDER_REV_FEATHER
  //#define MARAUDER_CYD_MICRO // 2432S028
  //#define MARAUDER_CYD_2USB // Another 2432S028 but it has tWo UsBs OoOoOoO
  //#define MARAUDER_CYD_GUITION // ESP32-2432S024 GUITION
  //#define MARAUDER_CYD_3_5_INCH
  //#define MARAUDER_C5
  //#define MARAUDER_T_DONGLE_C5
  //#define MARAUDER_CARDPUTER
  //#define MARAUDER_CARDPUTER_ADV
  //#define MARAUDER_V8
  //#define MARAUDER_PANCAKE
  //#define MARAUDER_MINI_V3
  //#define MARAUDER_M5_NANO_C6
  //#define DUAL_MINI_C5
  //#define MARAUDER_POOM
  // Waveshare ESP32-C5-Touch-LCD-3.5 board. Same silicon/panel class as the
  // Pancake V8 (ESP32-C5, ST7796 320x480, FT6336), so reuse Pancake's verified
  // C5 feature + geometry logic and override only this board's differing pins below.
  //#define MARAUDER_WS_C5_35
  #ifdef MARAUDER_WS_C5_35
    #define MARAUDER_PANCAKE
    #define MARAUDER_WS_C5_35_OVERRIDE
  #endif
  //// END BOARD TARGETS

  // The official Arduino board package supplies this identifier for the XIAO
  // ESP32-C5. Auto-select the matching Marauder profile so every translation
  // unit receives the same hardware contract, including the generated sketch.
  #if defined(ARDUINO_XIAO_ESP32C5) && !defined(XIAO_ESP32_C5)
    #define XIAO_ESP32_C5
  #endif

  // Allocated only while settings are loaded or updated. This accommodates
  // five saved WiFi profiles without permanently caching their passwords.
  #define JSON_SETTING_SIZE 6144

#define MARAUDER_VERSION "v1.22.0"

  #define GRAPH_REFRESH   100

  #define TRACK_EVICT_SEC 90 // Seconds before marking tracked MAC as tombstone

  #define DUAL_BAND_CHANNELS 51

  #define DISPLAY_BUFFER_LIMIT 20

  #define MODE_OFF 0
  #define MODE_RAINBOW 1
  #define MODE_ATTACK 2
  #define MODE_SNIFF 3
  #define MODE_CUSTOM 4

  //// HARDWARE NAMES
  #ifdef MARAUDER_M5STICKC
    #define HARDWARE_NAME "M5Stick-C Plus"
  #elif defined(MARAUDER_M5STICKCP2)
    #define HARDWARE_NAME "M5Stick-C Plus2"
  #elif defined(MARAUDER_M5STACK_CORE2_AWS)
    #define HARDWARE_NAME "M5Stack Core2 for AWS"
  #elif defined(MARAUDER_CARDPUTER)
    #define HARDWARE_NAME "M5 Cardputer"
  #elif defined(MARAUDER_CARDPUTER_ADV)
    #define HARDWARE_NAME "M5 Cardputer ADV"
  #elif defined(MARAUDER_MINI)
    #define HARDWARE_NAME "Marauder Mini"
  #elif defined(MARAUDER_V7)
    #define HARDWARE_NAME "Marauder v7"
  #elif defined(MARAUDER_V7_1)
    #define HARDWARE_NAME "Marauder v7.1"
  #elif defined(MARAUDER_REV_FEATHER)
    #define HARDWARE_NAME "Adafruit Feather ESP32-S2 Reverse TFT"
  #elif defined(MARAUDER_V4)
    #define HARDWARE_NAME "Marauder v4"
  #elif defined(MARAUDER_V6)
    #define HARDWARE_NAME "Marauder v6"
  #elif defined(MARAUDER_V6_1)
    #define HARDWARE_NAME "Marauder v6.1"
  #elif defined(MARAUDER_CYD_MICRO)
    #define HARDWARE_NAME "CYD 2432S028"
  #elif defined(MARAUDER_CYD_2USB)
    #define HARDWARE_NAME "CYD 2432S028 2USB"
  #elif defined(MARAUDER_CYD_3_5_INCH)
    #define HARDWARE_NAME "CYD 3.5inch"
  #elif defined(MARAUDER_CYD_GUITION)
    #define HARDWARE_NAME "CYD 2432S024 GUITION"
  #elif defined(MARAUDER_KIT)
    #define HARDWARE_NAME "Marauder Kit"
  #elif defined(MARAUDER_FLIPPER)
    #define HARDWARE_NAME "Flipper Zero Dev Board"
  #elif defined(MARAUDER_MULTIBOARD_S3)
    #define HARDWARE_NAME "Flipper Zero Multi Board S3"
  #elif defined(ESP32_LDDB)
    #define HARDWARE_NAME "ESP32 LDDB"
  #elif defined(MARAUDER_DEV_BOARD_PRO)
    #define HARDWARE_NAME "Flipper Zero Dev Board Pro"
  #elif defined(XIAO_ESP32_S3)
    #define HARDWARE_NAME "XIAO ESP32 S3"
  #elif defined(XIAO_ESP32_C5)
    #define HARDWARE_NAME "Seeed Studio XIAO ESP32-C5"
  #elif defined(MARAUDER_C5)
    #define HARDWARE_NAME "ESP32-C5 DevKit"
  #elif defined(MARAUDER_T_DONGLE_C5)
    #define HARDWARE_NAME "LilyGo T-Dongle C5"
  #elif defined(MARAUDER_V8)
    #define HARDWARE_NAME "Marauder v8"
  #elif defined(MARAUDER_PANCAKE)
    #define HARDWARE_NAME "Pancake Marauder V8"
  #elif defined(MARAUDER_MINI_V3)
    #define HARDWARE_NAME "Marauder Mini v3"
  #elif defined(DUAL_MINI_C5)
    #define HARDWARE_NAME "Dual Mini C5"
  #elif defined(MARAUDER_M5_NANO_C6)
    #define HARDWARE_NAME "M5 Nano C6"
  #elif defined(MARAUDER_POOM)
    #define HARDWARE_NAME "POOM"
  #else
    #define HARDWARE_NAME "ESP32"
  #endif

  //// END HARDWARE NAMES

  //// FCC MODULE IDENTIFIERS
  // These identify the installed radio module, not a separate end-product grant.
  #if defined(MARAUDER_V8) || defined(MARAUDER_MINI_V3) || defined(MARAUDER_C5)
    #define FCC_ID "2AC7Z-ESPC5WROOMU"
  #elif defined(MARAUDER_V4) || defined(MARAUDER_V6) || defined(MARAUDER_V6_1) || \
        defined(MARAUDER_V7) || defined(MARAUDER_V7_1) || defined(MARAUDER_MINI) || \
        defined(MARAUDER_KIT)
    #define FCC_ID "2AC7Z-ESP32WROOM32U"
  #elif defined(MARAUDER_DEV_BOARD_PRO)
    #define FCC_ID "2AC7Z-ESP32WROOM32E"
  #else
    #define FCC_ID "See hardware label"
  #endif

  //// END FCC MODULE IDENTIFIERS

 //// BOARD FEATURES
 #if defined(DUAL_MINI_C5)
    #define MARAUDER_MINI_V3
 #endif

  // CSI is provided by every ESP32-family target in the supported build
  // matrix. Chip-specific configuration and sample decoding live in
  // CsiMotionMonitor; do not infer the sample format from this capability.
  #if defined(MARAUDER_M5STICKC) || defined(MARAUDER_M5STICKCP2) || \
      defined(MARAUDER_M5STACK_CORE2_AWS) || \
      defined(MARAUDER_MINI) || defined(MARAUDER_V4) || defined(MARAUDER_V6) || \
      defined(MARAUDER_V6_1) || defined(MARAUDER_V7) || defined(MARAUDER_V7_1) || \
      defined(MARAUDER_KIT) || defined(GENERIC_ESP32) || defined(MARAUDER_FLIPPER) || \
      defined(MARAUDER_MULTIBOARD_S3) || defined(ESP32_LDDB) || \
      defined(MARAUDER_DEV_BOARD_PRO) || defined(XIAO_ESP32_S3) || \
      defined(XIAO_ESP32_C5) || defined(MARAUDER_REV_FEATHER) || \
      defined(MARAUDER_CYD_MICRO) || defined(MARAUDER_CYD_2USB) || \
      defined(MARAUDER_CYD_GUITION) || defined(MARAUDER_CYD_3_5_INCH) || \
      defined(MARAUDER_C5) || defined(MARAUDER_T_DONGLE_C5) || \
      defined(MARAUDER_CARDPUTER) || defined(MARAUDER_CARDPUTER_ADV) || \
      defined(MARAUDER_V8) || defined(MARAUDER_PANCAKE) || \
      defined(MARAUDER_MINI_V3) || defined(MARAUDER_M5_NANO_C6) || \
      defined(MARAUDER_POOM)
    #define HAS_CSI_MOTION
  #endif

  #if defined(MARAUDER_MINI_V3) || defined(MARAUDER_V7) || \
      defined(MARAUDER_V7_1) || defined(MARAUDER_CARDPUTER) || \
      defined(MARAUDER_CARDPUTER_ADV) || defined(MARAUDER_M5STICKC) || \
      defined(MARAUDER_M5STICKCP2) || defined(MARAUDER_MINI) || \
      defined(MARAUDER_M5STACK_CORE2_AWS) || \
      defined(MARAUDER_REV_FEATHER)
    #define HAS_CSI_BUTTON_CONTROLS
  #endif

  #if defined(MARAUDER_M5STICKC) || defined(MARAUDER_M5STICKCP2)
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
      #if defined(MARAUDER_M5STICKC)
        #define HAS_AXP192
      #else
        #define HAS_TP4057
      #endif
    #define HAS_BT
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    #define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_DIRECT_UPLOAD
  #endif

  #if defined(MARAUDER_M5STACK_CORE2_AWS)
    #define HAS_BT
    #define HAS_BUTTONS
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_BATTERY
    #define HAS_PSRAM
    #define HAS_FACES_KEYBOARD
    #define HAS_DIRECT_UPLOAD
    #define HAS_CSI_BUTTON_CONTROLS
    #define HAS_IDF_3
    #define HAS_NIMBLE_2
    #define HAS_AXP192
    #define HAS_TOUCH
    #define HAS_CAP_TOUCH
    #define HAS_CORE2_BUTTONS
  #endif

  #if defined(MARAUDER_CARDPUTER) || defined(MARAUDER_CARDPUTER_ADV)
    //#define FLIPPER_ZERO_HAT
    #define HAS_MINI_KB
    #define HAS_BT
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_BATTERY
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD

    #ifdef MARAUDER_CARDPUTER_ADV
      #define HAS_BATTERY
      #define BATTERY_ADC_PIN 10
      #define HAS_NEOPIXEL_LED
    #endif
  #endif

  #ifdef MARAUDER_MINI
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_MINI_KB
    #define HAS_BT
    #define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    //#define HAS_C5_SD
    #define HAS_SIMPLEX_DISPLAY
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_V7
    //#define FLIPPER_ZERO_HAT
    #define HAS_MINI_KB
    #define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_C5_SD
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_V7_1
    //#define FLIPPER_ZERO_HAT
    #define HAS_MINI_KB
    #define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_PSRAM
    //#define HAS_NIMBLE_2
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_REV_FEATHER
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    //#define HAS_BT
    #define HAS_MINI_KB
    #define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_V4
    #define HAS_TOUCH
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
      #define HAS_IP5306
    #define HAS_BT
    //#define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_C5_SD
    #define HAS_DIRECT_UPLOAD
  #endif

  #if defined(MARAUDER_V6) || defined(MARAUDER_V6_1)
    #define HAS_TOUCH
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
      #define HAS_IP5306
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_C5_SD
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_CYD_MICRO
    #define HAS_TOUCH
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_CYD_TOUCH
    //#define HAS_NIMBLE_2
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_CYD_2USB
    #define HAS_TOUCH
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_CYD_TOUCH
    #define HAS_CYD_PORTRAIT
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_CYD_3_5_INCH
    #define HAS_TOUCH
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    //#define HAS_CYD_TOUCH
    #define HAS_SEPARATE_SD
    #define HAS_CYD_PORTRAIT
    //#define HAS_NIMBLE_2
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_CYD_GUITION
    #define HAS_TOUCH
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    #define HAS_BT_REMOTE
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    //#define HAS_CYD_TOUCH
    //#define HAS_NIMBLE_2
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_KIT
    #define HAS_TOUCH
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_C5_SD
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef GENERIC_ESP32
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    //#define HAS_SD
    //#define HAS_TEMP_SENSOR
    //#define HAS_GPS
    //#define HAS_NIMBLE_2
  #endif

  #ifdef MARAUDER_FLIPPER
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    //#define HAS_BT
    //#define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    #define HAS_GPS
    #define HAS_SD
    #define USE_SD
    #define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_MULTIBOARD_S3
    #define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    #define HAS_GPS
    #define HAS_SD
    #define USE_SD
    //#define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef ESP32_LDDB
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    #define HAS_SD
    #define USE_SD
    //#define HAS_TEMP_SENSOR
    //#define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    //#define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_DEV_BOARD_PRO
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    #define HAS_SD
    #define USE_SD
    //#define HAS_TEMP_SENSOR
    #define HAS_GPS
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef XIAO_ESP32_S3
    #define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    //#define HAS_SD
    //#define HAS_TEMP_SENSOR
    //#define HAS_GPS
  #endif

  #ifdef XIAO_ESP32_C5
    // Headless native-USB target. GPIO13/GPIO14 are reserved for USB D-/D+.
    #define HAS_BT
    #define HAS_GPS
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define XIAO_LED_PIN 27
  #endif

  #ifdef MARAUDER_C5
    //#define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    //#define HAS_SCREEN
    #define HAS_GPS
    #define HAS_C5_SD
    #define HAS_SD
    #define USE_SD
    #define HAS_DUAL_BAND
    //#define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_T_DONGLE_C5
    #define HAS_BT
    #define HAS_T_DONGLE_DISPLAY
    #define HAS_T_DONGLE_LED
    #define T_DONGLE_LED_DATA_PIN 2
    #define T_DONGLE_LED_CLOCK_PIN 6
    #define T_DONGLE_TFT_CS_PIN 10
    #define T_DONGLE_SPI_SCLK_PIN 6
    #define T_DONGLE_SPI_MISO_PIN 7
    #define T_DONGLE_SPI_MOSI_PIN 2
    #define HAS_GPS
    #define HAS_C5_SD
    #define HAS_SD
    #define USE_SD
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_V8
    #define HAS_TOUCH
    //#define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
    #define HAS_BT
    //#define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_GPS
    #define HAS_C5_SD
    #define HAS_SD
    #define USE_SD
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_ACT_LED
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_PANCAKE
    #define HAS_TOUCH
    #define HAS_CAP_TOUCH
    //#define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    #define HAS_BATTERY
    #define HAS_BT
    #define HAS_BUTTONS
    #define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_SCREEN
    #define HAS_FULL_SCREEN
    #define HAS_GPS
    #define HAS_C5_SD
    #define HAS_SD
    #define USE_SD
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_MINI_V3
    //#define HAS_TOUCH
    //#define HAS_FLIPPER_LED
    //#define FLIPPER_ZERO_HAT
    //#define HAS_BATTERY
    #define HAS_BT
    #define HAS_BUTTONS
    //#define HAS_NEOPIXEL_LED
    //#define HAS_PWR_MGMT
    #define HAS_MINI_KB
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_GPS
    #define HAS_C5_SD
    #define HAS_SD
    #define USE_SD
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    //#define HAS_TEMP_SENSOR
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    //#define HAS_SIMPLEX_DISPLAY
    #define HAS_DIRECT_UPLOAD
  #endif

  #ifdef MARAUDER_POOM
    #define HAS_BT
    #define HAS_BUTTONS
    #define HAS_MINI_KB
    #define HAS_NEOPIXEL_LED
    #define HAS_SCREEN
    #define HAS_MINI_SCREEN
    #define HAS_SD
    #define USE_SD
    #define HAS_C5_SD
    #define HAS_DUAL_BAND
    #define HAS_PSRAM
    #define HAS_NIMBLE_2
    #define HAS_IDF_3
    #define HAS_DIRECT_UPLOAD
  #endif

  #if defined(MARAUDER
