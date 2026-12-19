#include "MenuFunctions.h"
#include "MenuMarquee.h"
#include "CommandLine.h"
#include "BlerpCheck.h"
#include "OwnedListLifecycle.h"
#include "CensorText.h"
#include "lang_var.h"
#if defined(HAS_CSI_MOTION)
  #include "CsiMotionMonitor.h"
#endif

#ifdef HAS_SCREEN

extern const unsigned char menu_icons[][66];
extern LinkedList<AccessPoint>* access_points;
extern LinkedList<Station>* stations;
extern LinkedList<AirTag>* airtags;
extern LinkedList<Flipper>* flippers;
extern LinkedList<BleDevice>* ble_devices;
extern CommandLine cli_obj;

namespace {
String screenName(String value) {
  if (!settings_obj.loadSetting<bool>("Censor")) return value;
  for (size_t i = 3; i < value.length(); ++i) value.setCharAt(i, 'X');
  return value;
}

String screenMac(String value) {
  if (!settings_obj.loadSetting<bool>("Censor")) return value;
  size_t digits = 0;
  for (size_t i = 0; i < value.length(); ++i) {
    if (!isxdigit(static_cast<unsigned char>(value[i]))) continue;
    if (digits >= 4) value.setCharAt(i, 'X');
    ++digits;
  }
  return value;
}

String screenIdentifier(const String& value) {
  return CensorText::looksLikeMac(value.c_str()) ? screenMac(value) : screenName(value);
}

bool parseGeofenceNumber(const String& value, double& parsed) {
  char* end = nullptr;
  parsed = strtod(value.c_str(), &end);
  return end != value.c_str() && *end == '\0' && isfinite(parsed);
}
}

#ifdef HAS_MINI_SCREEN
void MenuFunctions::drawMiniMenuButton(int b, int x, bool selected, uint16_t text_offset) {
  if (!current_menu || !current_menu->list || x < 0 || x >= current_menu->list->size())
    return;

  MenuNode mini_node = current_menu->list->get(x);
  bool is_setting_node = (mini_node.icon == SETTINGS && mini_node.color == TFTLIGHTGREY);
  uint16_t color = is_setting_node ? (mini_node.selected ? TFT_GREEN : TFT_RED) : this->getColor(mini_node.color);
  int16_t button_x = KEY_X - (KEY_W / 2);
  int16_t button_y = (KEY_Y + (b * (KEY_H + KEY_SPACING_Y))) - (KEY_H / 2);

  uint16_t background = selected ? (is_setting_node ? TFT_LIGHTGREY : color) : TFT_BLACK;
  uint16_t text_color = (selected && !is_setting_node) ? TFT_BLACK : color;

  display_obj.tft.setFreeFont(NULL);
  display_obj.tft.setTextSize(1);
  display_obj.tft.setTextWrap(false);
  #ifdef MARAUDER_POOM
    // The POOM status bar owns rows 0-7. Mini-screen's historical -4
    // adjustment moves the first menu item into that reserved area.
    display_obj.tft.fillRect(button_x, button_y, KEY_W, KEY_H, background);
  #else
    display_obj.tft.fillRect(button_x, button_y - 4, KEY_W, KEY_H, background);
  #endif
  display_obj.tft.setTextColor(text_color, background);
  #ifdef MARAUDER_POOM
    display_obj.tft.setCursor(button_x + BUTTON_PADDING, button_y + 1);
  #else
    display_obj.tft.setCursor(button_x + BUTTON_PADDING, button_y + (KEY_H / 2) - 8);
  #endif
  display_obj.tft.print(this->menuLabelWindow(current_menu->list->get(x).name, text_offset));
}
#endif

String MenuFunctions::menuLabelWindow(const String& name, uint16_t offset) {
  const int16_t available_width = max(1, KEY_W - (2 * BUTTON_PADDING));

  #ifdef HAS_MINI_SCREEN
    display_obj.tft.setFreeFont(NULL);
    display_obj.tft.setTextSize(1);
  #else
    display_obj.tft.setFreeFont(MENU_FONT);
    display_obj.tft.setTextSize(KEY_TEXTSIZE);
  #endif

  if (offset >= name.length())
    offset = 0;

  String visible = name.substring(offset);
  while (visible.length() > 1 && display_obj.tft.textWidth(visible) > available_width)
    visible.remove(visible.length() - 1);

  return visible;
}

uint16_t MenuFunctions::menuLabelMaxOffset(const String& name) {
  const int16_t available_width = max(1, KEY_W - (2 * BUTTON_PADDING));
  uint16_t max_offset = 0;

  #ifdef HAS_MINI_SCREEN
    display_obj.tft.setFreeFont(NULL);
    display_obj.tft.setTextSize(1);
  #else
    display_obj.tft.setFreeFont(MENU_FONT);
    display_obj.tft.setTextSize(KEY_TEXTSIZE);
  #endif

  if (display_obj.tft.textWidth(name) > available_width) {
    max_offset = name.length() > 0 ? name.length() - 1 : 0;
    for (uint16_t offset = 1; offset < name.length(); offset++) {
      if (display_obj.tft.textWidth(name.substring(offset)) <= available_width) {
        max_offset = offset;
        break;
      }
    }
  }

  #ifdef HAS_FULL_SCREEN
    display_obj.tft.setFreeFont(NULL);
  #endif

  return max_offset;
}

void MenuFunctions::updateMenuMarquee(uint32_t current_time) {
  const bool menu_visible = (wifi_scan_obj.currentScanMode == WIFI_SCAN_OFF) ||
                            (wifi_scan_obj.currentScanMode == WIFI_CONNECTED) ||
                            (wifi_scan_obj.currentScanMode == OTA_UPDATE);

  if (!menu_visible || !current_menu || !current_menu->list ||
      current_menu->list->size() == 0 || current_menu->selected >= current_menu->list->size()) {
    marquee_menu = nullptr;
    marquee_selected = 0xFFFF;
    marquee_rendered_offset = 0;
    marquee_max_offset = 0;
    return;
  }

  if (marquee_menu != current_menu || marquee_selected != current_menu->selected) {
    marquee_menu = current_menu;
    marquee_selected = current_menu->selected;
    marquee_selected_since = current_time;
    marquee_rendered_offset = 0;
    marquee_max_offset = this->menuLabelMaxOffset(
      current_menu->list->get(current_menu->selected).name
    );
    return;
  }

  const uint16_t next_offset = MenuMarquee::offsetForElapsed(
    current_time - marquee_selected_since,
    marquee_max_offset
  );

  if (next_offset == marquee_rendered_offset)
    return;

  marquee_rendered_offset = next_offset;
  this->buttonSelected(
    current_menu->selected - menu_start_index,
    current_menu->selected,
    marquee_rendered_offset
  );
}

void MenuFunctions::buttonNotSelected(int b, int x) {
  if (x == -1)
    x = b;

  // Ensure b is within valid button index range
  b = (x - menu_start_index) % BUTTON_SCREEN_LIMIT;

  #ifdef HAS_MINI_SCREEN
    this->drawMiniMenuButton(b, x, false);
  #endif

  uint16_t color = (current_menu->list->get(x).icon == SETTINGS && current_menu->list->get(x).color == TFTLIGHTGREY) ? (current_menu->list->get(x).selected ? TFT_GREEN : TFT_RED) : this->getColor(current_menu->list->get(x).color);
  uint16_t icon_color = (current_menu->list->get(x).icon == SETTINGS && current_menu->list->get(x).color == TFTLIGHTGREY) ? TFT_LIGHTGREY : color;

  #ifdef HAS_FULL_SCREEN
    display_obj.tft.setFreeFont(MENU_FONT);
    display_obj.key[b].initButton(&display_obj.tft, KEY_X, KEY_Y + b * (KEY_H + KEY_SPACING_Y), KEY_W, KEY_H, TFT_BLACK, TFT_BLACK, color, (char*)"", KEY_TEXTSIZE);
    display_obj.key[b].drawButton(false, this->menuLabelWindow(current_menu->list->get(x).name));
    if ((current_menu->list->get(x).name != text09) && (current_menu->list->get(x).icon != 255))
          display_obj.tft.drawXBitmap(0,
                                      KEY_Y + (b * (KEY_H + KEY_SPACING_Y)) - (ICON_H / 2),
                                      menu_icons[current_menu->list->get(x).icon],
                                      ICON_W,
                                      ICON_H,
                                      TFT_BLACK,
                                      icon_color);
    display_obj.tft.setFreeFont(NULL);
  #endif
}

void MenuFunctions::buttonSelected(int b, int x, uint16_t text_offset) {
  if (x == -1)
    x = b;

  // Ensure b is within valid button index range
  b = (x - menu_start_index) % BUTTON_SCREEN_LIMIT;

  uint16_t color = this->getColor(current_menu->list->get(x).color);

  #ifdef HAS_MINI_SCREEN
    this->drawMiniMenuButton(b, x, true, text_offset);
  #endif

  #ifdef HAS_FULL_SCREEN
    display_obj.tft.setFreeFont(MENU_FONT);
    if (current_menu->list->get(x).icon == SETTINGS && current_menu->list->get(x).color == TFTLIGHTGREY) {
      uint16_t setting_color = current_menu->list->get(x).selected ? TFT_GREEN : TFT_RED;
      display_obj.key[b].initButton(&display_obj.tft, KEY_X, KEY_Y + b * (KEY_H + KEY_SPACING_Y), KEY_W, KEY_H, TFT_BLACK, TFT_LIGHTGREY, setting_color, (char*)"", KEY_TEXTSIZE);
      display_obj.key[b].drawButton(false, this->menuLabelWindow(current_menu->list->get(x).name, text_offset));
      display_obj.tft.drawXBitmap(0,
                                      KEY_Y + (b * (KEY_H + KEY_SPACING_Y)) - (ICON_H / 2),
                                      menu_icons[current_menu->list->get(x).icon],
                                      ICON_W,
                                      ICON_H,
                                      TFT_BLACK,
                                      TFT_LIGHTGREY);
    } else {
      display_obj.key[b].drawButton(true, this->menuLabelWindow(current_menu->list->get(x).name, text_offset));
      if ((current_menu->list->get(x).name != text09) && (current_menu->list->get(x).icon != 255))
            display_obj.tft.drawXBitmap(0,
                                        KEY_Y + (b * (KEY_H + KEY_SPACING_Y)) - (ICON_H / 2),
                                        menu_icons[current_menu->list->get(x).icon],
                                        ICON_W,
                                        ICON_H,
                                        TFT_BLACK,
                                        color);
    }
    display_obj.tft.setFreeFont(NULL);
  #endif
}

void MenuFunctions::displayMenuButtons() {
  #if defined(HAS_TOUCH) && !defined(MARAUDER_M5STACK_CORE2_AWS)
    // Draw lines to show each menu button
    for (int i = 0; i < 3; i++) {

      // Draw horizontal line on left
      display_obj.tft.drawLine(0,
                              TFT_HEIGHT / 3 * (i),
                              (TFT_WIDTH / 12) / 2,
                              TFT_HEIGHT / 3 * (i),
                              TFT_FARTGRAY);

      // Draw horizontal line on right
      display_obj.tft.drawLine(TFT_WIDTH - 1 - ((TFT_WIDTH / 12) / 2),
                              TFT_HEIGHT / 3 * (i),
                              TFT_WIDTH,
                              TFT_HEIGHT / 3 * (i),
                              TFT_FARTGRAY);

      // Draw vertical line on left
      display_obj.tft.drawLine(0,
                              (TFT_HEIGHT / 3 * (i)) - ((TFT_WIDTH / 12) / 2),
                              0,
                              (TFT_HEIGHT / 3 * (i)) + ((TFT_WIDTH / 12) / 2),
                              TFT_FARTGRAY);

      // Draw vertical line on right
      display_obj.tft.drawLine(TFT_WIDTH - 1,
                              (TFT_HEIGHT / 3 * (i)) - ((TFT_WIDTH / 12) / 2),
                              TFT_WIDTH - 1,
                              (TFT_HEIGHT / 3 * (i)) + ((TFT_WIDTH / 12) / 2),
                              TFT_FARTGRAY);
    }
  #endif
}

// Function to check menu input
void MenuFunctions::main(uint32_t currentTime)
{
  if (lazy_menu_release_pending && lazy_menu_release_pending != current_menu) {
    this->releaseLazyMenu(lazy_menu_release_pending);
    lazy_menu_release_pending = nullptr;
  }

  #ifdef HAS_MINI_SCREEN
    if (geofenceMenuRefreshPending) {
      geofenceMenuRefreshPending = false;
      this->buildGeofenceMenu();
    }
  #endif
  #ifdef HAS_SD
    if (sd_browser_release_pending && current_menu != &sdDeleteMenu)
      this->releaseSDDeleteBrowserResources();
  #endif
  if (saved_wifi_release_pending && current_menu != &savedWifiMenu) {
    this->releaseSavedWifiMenu();
    saved_wifi_release_pending = false;
  }

  #if defined(MARAUDER_CARDPUTER) || defined(MARAUDER_CARDPUTER_ADV) || defined(HAS_FACES_KEYBOARD)
    this->updateKeyboard();
  #endif

  // Some function exited and we need to go back to normal
  if (display_obj.exit_draw) {
    if (wifi_scan_obj.currentScanMode != WIFI_CONNECTED)
      wifi_scan_obj.currentScanMode = WIFI_SCAN_OFF;
    display_obj.exit_draw = false;
    this->orientDisplay();
  }
  if ((wifi_scan_obj.currentScanMode == WIFI_SCAN_OFF) ||
      (wifi_scan_obj.currentScanMode == WIFI_CONNECTED) ||
      (wifi_scan_obj.currentScanMode == OTA_UPDATE) ||
      (wifi_scan_obj.currentScanMode == ESP_UPDATE) ||
      (wifi_scan_obj.currentScanMode == SHOW_INFO) ||
      (wifi_scan_obj.currentScanMode == WIFI_SCAN_GPS_DATA) ||
      (wifi_scan_obj.currentScanMode == GPS_POI) ||
      (wifi_scan_obj.currentScanMode == GPS_TRACKER) ||
      (wifi_scan_obj.currentScanMode == WIFI_SCAN_GPS_NMEA)) {
    if (wifi_scan_obj.orient_display) {
      this->orientDisplay();
      wifi_scan_obj.orient_display = false;
    }
  }

  if (currentTime != 0) {
    if (currentTime - initTime >= BANNER_TIME) {
      this->initTime = millis();
      if ((wifi_scan_obj.currentScanMode != LV_JOIN_WIFI) &&
          (wifi_scan_obj.currentScanMode != LV_ADD_SSID) && (wifi_scan_obj.currentScanMode != WIFI_PACKET_MONITOR)) // GCOVR_EXCL_LINE -- Packet Monitor owns its full hardware display.
        this->updateStatusBar();

      // Do channel analyzer stuff
      if ((wifi_scan_obj.currentScanMode == WIFI_SCAN_CHAN_ANALYZER) ||
          (wifi_scan_obj.currentScanMode == BT_SCAN_ANALYZER)){
        #ifdef HAS_SCREEN
          this->setGraphScale(this->graphScaleCheck(wifi_scan_obj._analyzer_values));

          this->drawGraph(wifi_scan_obj._analyzer_values);
        #endif
      }

      if (wifi_scan_obj.currentScanMode == WIFI_SCAN_CHAN_ACT) {
        #ifdef HAS_SCREEN
          this->setGraphScale(this->graphScaleCheckSmall(wifi_scan_obj.channel_activity));

          this->drawGraphSmall(wifi_scan_obj.channel_activity);

        #endif
      }
    }
  }

  this->updateMenuMarquee(currentTime);


  boolean pressed = false;
  // This is code from bodmer's keypad example
  uint16_t t_x = 0, t_y = 0; // To store the touch coordinates

  // Get the display buffer out of the way
  if ((wifi_scan_obj.currentScanMode != WIFI_SCAN_OFF ) &&
      (wifi_scan_obj.currentScanMode != WIFI_CONNECTED) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_BEACON_SPAM) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_AP_SPAM) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_CSA) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_QUIET) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_AUTH) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_DEAUTH) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_DEAUTH_MANUAL) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_DEAUTH_TARGETED) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_BAD_MSG_TARGETED) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_BAD_MSG) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_SLEEP) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_SLEEP_TARGETED) &&
      (wifi_scan_obj.currentScanMode != BT_ATTACK_BLERP_CHECK) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_MIMIC) &&
	  (wifi_scan_obj.currentScanMode != WIFI_ATTACK_FUNNY_BEACON) &&
      (wifi_scan_obj.currentScanMode != WIFI_ATTACK_RICK_ROLL))
    #if defined(MARAUDER_V8)
      if (wifi_scan_obj.currentScanMode != WIFI_SCAN_CSI_MOTION)
    #endif
    display_obj.displayBuffer();


  int pre_getTouch = millis();

  #ifdef HAS_ILI9341
    if (!this->disable_touch)
      pressed = display_obj.updateTouch(&t_x, &t_y);
  #endif

  #ifdef MARAUDER_M5STACK_CORE2_AWS
    const bool front_control_touch = pressed && display_obj.isFrontButtonTouch();
    const bool core2_center_pressed = front_control_touch &&
        display_obj.menuButton(&t_x, &t_y, true, true) == SELECT_BUTTON;
    const bool core2_return_pressed = this->isKeyPressed(KEY_ENTER);
  #else
    const bool front_control_touch = false;
  #endif

  #ifdef MARAUDER_M5STACK_CORE2_AWS
    // Translate the controls that normally mean "tap/center to exit" into a
    // single Core2-wide stop action. This runs before feature-specific touch
    // handling so every non-blocking scan and recon view gets the same exit.
    if ((core2_center_pressed || core2_return_pressed) &&
        wifi_scan_obj.currentScanMode != WIFI_SCAN_OFF &&
        wifi_scan_obj.currentScanMode != WIFI_CONNECTED &&
        wifi_scan_obj.currentScanMode != OTA_UPDATE &&
        wifi_scan_obj.currentScanMode != ESP_UPDATE) {
      recon_obj.stop();
      wifi_scan_obj.StartScan(WIFI_SCAN_OFF);
      display_obj.init();
      changeMenu(current_menu, true);
      x = -1;
      y = -1;
      return;
    }
  #endif


  // Brightness gesture: hold top or bottom zone 1.5s to enter brightness mode
  #ifdef HAS_ILI9341
    bool touching_menu_control = false;
    if (pressed) {
      for (uint8_t b = BUTTON_ARRAY_LEN; b < BUTTON_ARRAY_LEN + 3; b++) {
        if (display_obj.key[b].contains(t_x, t_y)) {
          touching_menu_control = true;
          break;
        }
      }
    }
    if (pressed && !touching_menu_control &&
        (wifi_scan_obj.currentScanMode == WIFI_SCAN_OFF ||
                    wifi_scan_obj.currentScanMode == WIFI_CONNECTED)) {
      uint16_t zoneUp = TFT_HEIGHT * 25 / 100;
      uint16_t zoneDown = TFT_HEIGHT * 75 / 100;
      if (t_y < zoneUp || t_y >= zoneDown) {
        uint32_t hold_start = millis();
        uint16_t hx, hy;
        bool held = false;
        while (display_obj.updateTouch(&hx, &hy)) {
          if (millis() - hold_start >= 1500) {
            held = true;
            break;
          }
          delay(10);
        }
        if (held) {
          // Wait for release before entering brightness mode
          while (display_obj.updateTouch(&hx, &hy)) delay(10);
          this->brightnessMode();
          return;
        }
      }
    }
  #endif

  // POI button interception during wardrive — full width bottom bar
  #ifdef HAS_ILI9341
    if (pressed &&
        (wifi_scan_obj.currentScanMode == WIFI_SCAN_WAR_DRIVE ||
         wifi_scan_obj.currentScanMode == WIFI_SCAN_STATION_WAR_DRIVE)) {
      if (t_y >= (SCREEN_HEIGHT - 50)) {
        wifi_scan_obj.tagPOI(nullptr);
        // Brief green flash
        display_obj.tft.fillRect(0, SCREEN_HEIGHT - 50, SCREEN_WIDTH, 50, TFT_GREEN);
        display_obj.tft.setTextSize(2);
        #ifdef HAS_GPS
        if (gps_obj.getFixStatus())
          display_obj.tft.setTextColor(TFT_BLACK, TFT_GREEN);
        else
        #endif
          display_obj.tft.setTextColor(TFT_BLACK, TFT_RED);
        String poiFlash = "POI (" + String(wifi_scan_obj.poiCount) + ")";
        int16_t flashWidth = poiFlash.length() * 12;
        display_obj.tft.setCursor((SCREEN_WIDTH - flashWidth) / 2, SCREEN_HEIGHT - 33);
        display_obj.tft.print(poiFlash);
        delay(200);
        x = -1;
        y = -1;
        return;
      }
    }
  #endif

  // This is if there are scans/attacks going on
  #ifdef HAS_ILI9341
    if ((wifi_scan_obj.currentScanMode != WIFI_SCAN_OFF) &&
        (pressed) &&
        (!front_control_touch) &&
        (wifi_scan_obj.currentScanMode != WIFI_CONNECTED) &&
        (wifi_scan_obj.currentScanMode != OTA_UPDATE) &&
        (wifi_scan_obj.currentScanMode != ESP_UPDATE) &&
        (wifi_scan_obj.currentScanMode != SHOW_INFO) &&
        (wifi_scan_obj.currentScanMode != WIFI_SCAN_GPS_DATA) &&
        (wifi_scan_obj.currentScanMode != GPS_POI) &&
        (wifi_scan_obj.currentScanMode != GPS_TRACKER) &&
        (wifi_scan_obj.currentScanMode != WIFI_SCAN_GPS_NMEA))
    {
      #if defined(HAS_CSI_MOTION)
        if (wifi_scan_obj.currentScanMode == WIFI_SCAN_CSI_MOTION) {
          if (t_y < SCREEN_HEIGHT / 2) {
            csi_motion_obj.recalibrate();
          } else {
            wifi_scan_obj.StartScan(WIFI_SCAN_OFF);
            display_obj.init();
            changeMenu(current_menu, true);
          }
          x = -1;
          y = -1;
          return;
        }
      #endif
      // Stop the current scan
      if ((wifi_scan_obj.currentScanMode == WIFI_SCAN_SAE_COMMIT) ||
          (wifi_scan_obj.currentScanMode == WIFI_SCAN_DETECT_FOLLOW) ||
          (wifi_scan_obj.currentScanMode == WIFI_SCAN_STATION_WAR_DRIVE) ||
          (wifi_scan_obj.currentScanMode == WIFI_SCAN_STATION) ||
          (wifi_scan_obj.currentScanMode == WIFI_SCAN_WAR_DRIVE) ||
          (wifi_scan_obj.currentScanMode == W
