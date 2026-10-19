#pragma once

#include <cstring>
#include <map>
#include <string>

#include "esphome.h"
#include "esphome/components/api/custom_api_device.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/event/event.h"
#include "esphome/components/light/light_state.h"
#include "esphome/components/api/api_server.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "usb/usb_host.h"
#include "usb/hid_host.h"

static const char *TAG = "wharp_remote";

// Bump this on every handover to wharp_remote.h so it's obvious which build is actually
// flashed, independent of the wharp-core.yaml package-level "WHARP Build" sensor (that one
// tracks the whole device config; this one tracks just this component's source). Logged once
// at the top of setup() - see below.
static const char *const WHARP_REMOTE_BUILD = "2026-10-19-14-20";

// Every value handle_keypress() can pass as `event_type`, plus "unknown" for anything not in
// this list. Keep this in sync with the `event_types:` list in the YAML - the on-device
// event::Event::trigger() call silently drops any type that isn't declared there.
static const char *const KNOWN_EVENT_TYPES[] = {
    "unknown",
    // Navigation
    "up", "down", "left", "right", "ok", "back", "home", "menu", "escape",
    // Playback / volume
    "play", "pause", "play_pause", "stop", "record", "eject",
    "fast_forward", "rewind", "next", "previous",
    "volume_up", "volume_down", "mute",
    "channel_up", "channel_down",
    // Power / misc
    "power", "voice", "captions", "guide", "search",
    "red", "green", "blue", "yellow",
    "browser", "mail", "calculator", "files", "player", "forward",
    "zoom_in", "zoom_out",
    // Remote's own wheel / scroll buttons
    "trk_plus", "trk_minus",
    // Middle mouse button in gyro (air mouse) mode - left/right clicks report as ok/back
    "mouse_middle",
    // Activity buttons - no HID code of their own; fired via the IR key slots
    // (wharp-ir-keys.yaml) and paired with an activity in the router Blueprint's "Activity keys".
    "activity_1", "activity_2", "activity_3", "activity_4",
    "activity_5", "activity_6", "activity_7", "activity_8",
    // Paging (keyboard page)
    "page_up", "page_down", "page_home", "page_end", "insert", "delete",
    // Plain keyboard (only relevant if a real keyboard is ever plugged in)
    "enter", "esc", "backspace", "tab", "space",
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
    "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    // Uppercase - Shift+letter or Caps Lock active (XOR of the two, same as a real keyboard).
    // Matters for typing passwords on an on-screen keyboard via a Device Mapper.
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
    "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    "f1", "f2", "f3", "f4", "f5", "f6", "f7", "f8", "f9", "f10", "f11", "f12",
    "keypad_0", "keypad_1", "keypad_2", "keypad_3", "keypad_4",
    "keypad_5", "keypad_6", "keypad_7", "keypad_8", "keypad_9",
    "keypad_enter", "keypad_dot", "keypad_divide", "keypad_multiply", "keypad_subtract", "keypad_add",
    "minus", "equals", "left_bracket", "right_bracket", "backslash", "non_us_hash",
    "semicolon", "apostrophe", "grave", "comma", "period", "slash", "caps_lock",
    // Shifted forms of the two blocks above (US layout) - same keys, Shift held. See
    // keyboard_name()'s `shift` parameter.
    "exclamation", "at", "hash", "dollar", "percent", "caret", "ampersand", "asterisk",
    "left_paren", "right_paren", "underscore", "plus", "left_brace", "right_brace", "pipe",
    "non_us_tilde", "colon", "quote", "tilde", "left_angle", "right_angle", "question",
};

class WharpRemoteComponent : public esphome::Component, public esphome::api::CustomAPIDevice {
 public:
  esphome::text_sensor::TextSensor *last_key_sensor{nullptr};      // friendly name, e.g. "volume_up"
  esphome::text_sensor::TextSensor *last_key_hex_sensor{nullptr};  // raw report bytes, for diagnostics
  esphome::binary_sensor::BinarySensor *gyro_sensor{nullptr};
  esphome::binary_sensor::BinarySensor *usb_hid_host_ready_sensor{nullptr};
  esphome::event::Event *key_event{nullptr};             // fires one of KNOWN_EVENT_TYPES
  // Optional - only set if the wharp-status-light.yaml package is included (it wires this
  // up itself, via global_wharp_remote, in its own on_boot lambda - see below). Flashed
  // directly from C++ so the feedback is instant rather than waiting on a round trip
  // through the event entity and a Home Assistant automation.
  esphome::light::LightState *status_light{nullptr};
  // True once the USB Host + HID Host drivers have both installed successfully. Doesn't
  // mean a remote dongle is actually plugged in and enumerated - just that the receiver's
  // own USB stack came up. Set once, early in setup(), and never cleared afterwards.
  bool usb_hid_ready{false};

  // User-facing LED controls, wired up from wharp-status-light.yaml's switch/number
  // entities. Plain members rather than something fancier since they're only ever read by
  // update_status_light()/handle_keypress() and written from main-loop automations.
  bool led_enabled_{true};
  float status_brightness_{0.25f};  // 0..1, applied to whichever status color is showing
  float flash_brightness_{0.8f};    // 0..1, applied to the white key-press flash
  // True once a HID device has actually enumerated over USB - cleared again on detach. This
  // is "is a dongle physically plugged in", distinct from usb_hid_ready ("did our own USB
  // Host stack come up at all") - see hid_host_device_event_cb / hid_host_interface_callback.
  bool dongle_attached_{false};

  void set_led_enabled(bool enabled) {
    this->led_enabled_ = enabled;
    this->update_status_light();
  }
  void set_status_brightness(float brightness) {
    this->status_brightness_ = brightness;
    this->update_status_light();
  }
  void set_flash_brightness(float brightness) { this->flash_brightness_ = brightness; }

  // Recomputes the status light from current health. Just two signals now, so four colors:
  //   green   - dongle attached, Home Assistant connected (healthy)
  //   magenta - no dongle, Home Assistant connected
  //   orange  - dongle attached, Home Assistant NOT connected
  //   red     - no dongle, Home Assistant NOT connected
  // "Home Assistant connected" means the API connection specifically - wifi being down
  // always takes the API down with it, so there's no need to check wifi separately.
  // Called from wharp-status-light.yaml's wifi/api on_connect/on_disconnect triggers, and
  // from the USB callbacks below (via defer(), since those run on the HID background task,
  // not the main loop) - never from on_boot, since touching this light too early crashed on
  // real ESP32-S3 hardware (see the comment in that file).
  void update_status_light() {
    if (this->status_light == nullptr) return;
    if (!this->led_enabled_) {
      this->status_light->turn_off().perform();
      return;
    }
    bool ha_ok = esphome::api::global_api_server != nullptr && esphome::api::global_api_server->is_connected();
    float r, g, b;
    if (this->dongle_attached_ && ha_ok) {
      r = 0.0f; g = 1.0f; b = 0.0f;  // green
    } else if (!this->dongle_attached_ && ha_ok) {
      r = 1.0f; g = 0.0f; b = 1.0f;  // magenta
    } else if (this->dongle_attached_ && !ha_ok) {
      r = 1.0f; g = 0.6f; b = 0.0f;  // orange
    } else {
      r = 1.0f; g = 0.0f; b = 0.0f;  // red
    }
    this->status_light->turn_on().set_rgb(r, g, b).set_brightness(this->status_brightness_).perform();
  }

  void setup() override {
    ESP_LOGI(TAG, "wharp_remote.h build: %s", WHARP_REMOTE_BUILD);
    ESP_LOGI(TAG, "Installing USB Host Library...");

    const usb_host_config_t host_config = {
        .skip_phy_setup = false,
        .intr_flags = ESP_INTR_FLAG_LEVEL1,
    };
    esp_err_t err = usb_host_install(&host_config);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
      ESP_LOGE(TAG, "Failed to install USB Host driver: 0x%x", err);
      if (this->usb_hid_host_ready_sensor != nullptr) {
        this->usb_hid_host_ready_sensor->publish_state(false);
      }
      return;
    }

    const hid_host_driver_config_t hid_host_config = {
        .create_background_task = true,
        .task_priority = 5,
        .stack_size = 4096,
        .core_id = 0,
        .callback = WharpRemoteComponent::hid_host_device_event_cb,
        .callback_arg = this,
    };
    err = hid_host_install(&hid_host_config);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
      ESP_LOGE(TAG, "Failed to install HID Host driver: 0x%x", err);
      if (this->usb_hid_host_ready_sensor != nullptr) {
        this->usb_hid_host_ready_sensor->publish_state(false);
      }
      return;
    }

    vTaskDelay(pdMS_TO_TICKS(100));
    xTaskCreatePinnedToCore(WharpRemoteComponent::usb_lib_task, "usb_events", 4096, nullptr, 2, nullptr, 0);
    ESP_LOGI(TAG, "USB Host initialized safely...");
    this->usb_hid_ready = true;
    if (this->usb_hid_host_ready_sensor != nullptr) {
      this->usb_hid_host_ready_sensor->publish_state(true);
    }

    // Gyro state is derived from pointer motion: "on" while movement reports keep arriving,
    // "off" once none have been seen for GYRO_TIMEOUT_MS. Runs on the main loop, so it is
    // safe to publish states and fire events from here.
    this->set_interval("gyro_watch", 500, [this]() {
      uint32_t last = this->last_motion_ms_;
      bool active = last != 0 && (esphome::millis() - last) < GYRO_TIMEOUT_MS;
      if (active == this->gyro_active_) return;
      this->gyro_active_ = active;
      ESP_LOGD(TAG, "Gyro mode %s", active ? "ON" : "OFF");

      if (this->gyro_sensor != nullptr) {
        this->gyro_sensor->publish_state(active);
      }
    });

    // Firmware-driven hold-to-repeat ("ramp") for volume up/down. The dongle does not itself
    // resend the consumer usage while a key is held, so this is timed entirely on our side:
    // once volume_up/volume_down has been held past REPEAT_INITIAL_DELAY_MS, extra presses are
    // synthesised, at an interval that shortens from REPEAT_MAX_INTERVAL_MS down to
    // REPEAT_MIN_INTERVAL_MS the longer the key stays held.
    this->set_interval("volume_repeat", 50, [this]() {
      RepeatKey key = this->held_key_;
      if (key == RepeatKey::NONE) {
        this->next_repeat_ms_ = 0;
        this->last_seen_held_since_ = 0;
        return;
      }

      uint32_t since = this->held_since_ms_;
      if (since == 0) return;
      if (since != this->last_seen_held_since_) {
        // New hold (either a fresh press, or a switch from one volume key to the other) -
        // restart the ramp from scratch.
        this->last_seen_held_since_ = since;
        this->next_repeat_ms_ = 0;
      }

      uint32_t now = esphome::millis();
      uint32_t held_for = now - since;
      if (held_for < REPEAT_INITIAL_DELAY_MS) return;

      if (this->next_repeat_ms_ == 0) {
        this->next_repeat_ms_ = now;  // due immediately once the initial delay has elapsed
      }
      if ((int32_t) (now - this->next_repeat_ms_) < 0) return;  // not due yet

      uint32_t ramp_elapsed = held_for - REPEAT_INITIAL_DELAY_MS;
      uint32_t interval;
      if (ramp_elapsed >= REPEAT_RAMP_DURATION_MS) {
        interval = REPEAT_MIN_INTERVAL_MS;
      } else {
        uint32_t span = REPEAT_MAX_INTERVAL_MS - REPEAT_MIN_INTERVAL_MS;
        interval = REPEAT_MAX_INTERVAL_MS - (span * ramp_elapsed) / REPEAT_RAMP_DURATION_MS;
      }
      this->next_repeat_ms_ = now + interval;

      this->handle_keypress(key == RepeatKey::VOLUME_UP ? "volume_up" : "volume_down", "repeat");
    });
  }

  // `event_type` MUST be one of KNOWN_EVENT_TYPES - it is what gets fired on the HA event
  // entity. `display_name` is only for the text sensor / logs and can be more specific (e.g. a
  // raw hex code) when the key isn't recognised.
  void handle_keypress(const std::string &event_type, const std::string &display_name, const std::string &hex_str) {
    ESP_LOGI(TAG, "Key Event: %s [%s] (%s)", display_name.c_str(), event_type.c_str(), hex_str.c_str());

    this->defer([this, event_type, display_name, hex_str]() {
      if (this->last_key_sensor != nullptr) {
        this->last_key_sensor->publish_state(display_name);
      }
      if (this->last_key_hex_sensor != nullptr) {
        this->last_key_hex_sensor->publish_state(hex_str);
      }
      if (this->key_event != nullptr) {
        this->key_event->trigger(event_type);
      }
      if (this->status_light != nullptr && this->led_enabled_) {
        // set_flash_length() automatically restores whatever the light was
        // doing beforehand (its health-status color/effect) once the flash
        // ends - no need to save/restore state ourselves.
        this->status_light->turn_on()
            .set_rgb(1.0f, 1.0f, 1.0f)
            .set_brightness(this->flash_brightness_)
            .set_flash_length(150)
            .perform();
      }
    });
  }

  // Convenience overload for names that are already both the event type and the display name.
  void handle_keypress(const std::string &name, const std::string &hex_str) { handle_keypress(name, name, hex_str); }

 private:
  // Previous-report state, used to fire an event only on a new press.
  // All reports arrive on the single HID background task, so no locking is needed.
  uint8_t prev_keys_[6] = {0};
  uint8_t prev_mods_{0};
  // Toggled on every genuine Caps Lock press (0x39) - a real keyboard dongle never changes
  // which raw usage code it sends based on Caps Lock state, it just reports the same key;
  // tracking the on/off toggle and applying it to letters is entirely the host's job, which
  // is us. Needed for password entry on-screen, where case matters.
  bool caps_lock_active_{false};
  uint16_t prev_consumer_{0};
  uint8_t prev_buttons_{0};
  uint8_t prev_sysctrl_{0};
  // False immediately after every (re)attach - see handle_system_control(). Reset on each
  // attach/detach in the USB callbacks below.
  bool sysctrl_synced_{false};

  // Gyro / pointer-motion tracking
  static constexpr uint32_t GYRO_TIMEOUT_MS = 5000;

  // Set to true to log every raw HID report (useful when working out a new remote).
  static constexpr bool LOG_RAW_REPORTS = false;
  volatile uint32_t last_motion_ms_{0};  // written by the HID task, read by the main loop
  bool gyro_active_{false};              // main loop only

  // ---------------------------------------------------------------- volume hold-to-repeat
  enum class RepeatKey : uint8_t { NONE = 0, VOLUME_UP, VOLUME_DOWN };

  static constexpr uint32_t REPEAT_INITIAL_DELAY_MS = 500;   // hold time before repeats start
  static constexpr uint32_t REPEAT_MAX_INTERVAL_MS = 350;    // repeat spacing right after the delay
  static constexpr uint32_t REPEAT_MIN_INTERVAL_MS = 80;     // repeat spacing once fully ramped up
  static constexpr uint32_t REPEAT_RAMP_DURATION_MS = 3000;  // time to go from max to min interval

  volatile RepeatKey held_key_{RepeatKey::NONE};  // written by the HID task, read by the main loop
  volatile uint32_t held_since_ms_{0};            // written by the HID task, read by the main loop
  uint32_t next_repeat_ms_{0};                    // main loop only
  uint32_t last_seen_held_since_{0};              // main loop only

  void note_motion() {
    uint32_t now = esphome::millis();
    last_motion_ms_ = now ? now : 1;
  }

  // ---------------------------------------------------------------- name tables
  //
  // Both tables return the *event type* directly (lowercase, no KEY_/MEDIA_ prefix) - it is
  // fired on the HA event entity as-is, and also used as the sensor/log display name, since a
  // recognised key's event type and display name are the same string. An unrecognised code
  // returns "" so the caller can fall back to a safe "unknown" event type while still showing
  // the raw hex value.

  // HID Keyboard/Keypad page (0x07). `shift` is whether a Shift modifier bit was set on the
  // same report - needed because remote #3's number/symbol row doubles as an ALT-style legend
  // printed on each key (e.g. "!" on the S key), reachable only by holding Shift, and the raw
  // usage code alone (0x1E etc.) doesn't distinguish "1" from "!" - that's entirely carried by
  // the modifier byte. Confirmed from a user-captured hex/symbol mapping against remote #3's
  // keys (docs/alt-key-mapper.md): every mismatch between what's printed on a key and what
  // WHARP reported was a case where Shift was set on the wire but ignored here.
  // `letters_upper` is shift XOR caps-lock-active, computed by the caller - real-keyboard
  // semantics, where Shift temporarily inverts whatever Caps Lock currently has set.
  static std::string keyboard_name(uint8_t u, bool shift, bool letters_upper) {
    if (u >= 0x04 && u <= 0x1D) {
      char c = (char) ((letters_upper ? 'A' : 'a') + (u - 0x04));
      return std::string(1, c);
    }
    if (u >= 0x1E && u <= 0x27) {
      if (shift) {
        // US-layout shifted digit row: 1!  2@  3#  4$  5%  6^  7&  8*  9(  0)
        static const char *const SHIFTED_DIGITS[] = {
            "exclamation", "at", "hash", "dollar", "percent",
            "caret", "ampersand", "asterisk", "left_paren", "right_paren",
        };
        return SHIFTED_DIGITS[u - 0x1E];
      }
      if (u == 0x27) return "0";
      return std::string(1, (char) ('1' + (u - 0x1E)));
    }
    if (u >= 0x3A && u <= 0x45) return "f" + std::to_string(u - 0x3A + 1);
    if (u >= 0x59 && u <= 0x61) return "keypad_" + std::string(1, (char) ('1' + (u - 0x59)));
    if (u == 0x62) return "keypad_0";
    if (u >= 0x2D && u <= 0x39) {
      // Punctuation/symbol block - contiguous in the HID spec, but the
      // characters aren't sequential like a-z, so a lookup table rather
      // than arithmetic. US-layout unshifted and shifted forms, same key.
      static const char *const PUNCT[] = {
          "minus", "equals", "left_bracket", "right_bracket", "backslash",
          "non_us_hash", "semicolon", "apostrophe", "grave", "comma",
          "period", "slash", "caps_lock",
      };
      static const char *const PUNCT_SHIFTED[] = {
          "underscore", "plus", "left_brace", "right_brace", "pipe",
          "non_us_tilde", "colon", "quote", "tilde", "left_angle",
          "right_angle", "question", "caps_lock",  // caps_lock: no shifted form
      };
      return (shift ? PUNCT_SHIFTED : PUNCT)[u - 0x2D];
    }
    if (u >= 0x54 && u <= 0x57) {
      static const char *const KEYPAD_OP[] = {"keypad_divide", "keypad_multiply", "keypad_subtract", "keypad_add"};
      return KEYPAD_OP[u - 0x54];
    }
    switch (u) {
      // Keyboard-page Enter doubles as this D-pad's center/OK button (same remote sends a
      // left-click for the same physical button in gyro mode, handled in handle_mouse() as
      // "ok" - keep both modes consistent, same precedent as the arrow keys below mapping to
      // "up"/"down"/"left"/"right" rather than generic keyboard names).
      case 0x28: return "ok";
      case 0x29: return "esc";
      case 0x2A: return "backspace";
      case 0x2B: return "tab";
      case 0x2C: return "space";
      case 0x49: return "insert";
      case 0x4A: return "page_home";  // cursor Home, distinct from the remote's Home/menu button
      case 0x4C: return "delete";
      case 0x4B: return "page_up";
      case 0x4D: return "page_end";
      case 0x4E: return "page_down";
      case 0x4F: return "right";
      case 0x50: return "left";
      case 0x51: return "down";
      case 0x52: return "up";
      case 0x58: return "keypad_enter";
      case 0x63: return "keypad_dot";
      case 0x65: return "menu";  // Application/context-menu key
      default: return "";
    }
  }

  // HID Consumer page (0x0C)
  static std::string consumer_name(uint16_t u) {
    switch (u) {
      case 0x0030: return "power";
      case 0x0040: return "menu";
      case 0x0041: return "ok";  // "Menu Pick"
      case 0x0042: return "up";
      case 0x0043: return "down";
      case 0x0044: return "left";
      case 0x0045: return "right";
      case 0x0046: return "escape";  // Menu Escape
      case 0x0061: return "captions";
      case 0x0069: return "red";
      case 0x006A: return "green";
      case 0x006B: return "blue";
      case 0x006C: return "yellow";
      case 0x008D: return "guide";
      case 0x009C: return "channel_up";
      case 0x009D: return "channel_down";
      case 0x00B0: return "play";
      case 0x00B1: return "pause";
      case 0x00B2: return "record";
      case 0x00B8: return "eject";
      case 0x0183: return "player";  // AL Consumer Control Configuration
      case 0x008A: return "browser";  // confirmed: the key marked with the old Internet
                                       // Explorer logo on the third remote - not the
                                       // standard "AL Internet Browser" code (0x0196,
                                       // below), but clearly the same intent
      case 0x018A: return "mail";
      case 0x0192: return "calculator";
      case 0x0194: return "files";
      case 0x0196: return "browser";
      case 0x0221: return "search";
      case 0x0225: return "forward";
      case 0x022D: return "zoom_in";   // AC Zoom In - inferred from spec, confirm if seen on the wire
      case 0x022E: return "zoom_out";  // AC Zoom Out - confirmed: "Magnify minus" on the third remote
      case 0x00B3: return "fast_forward";
      case 0x00B4: return "rewind";
      case 0x00B5: return "next";
      case 0x00B6: return "previous";
      case 0x00B7: return "stop";
      case 0x00CD: return "play_pause";
      case 0x00CF: return "voice";  // Voice Command (mic button)
      case 0x00E2: return "mute";
      case 0x00E9: return "volume_up";
      case 0x00EA: return "volume_down";
      case 0x0223: return "home";  // AC Home
      case 0x0224: return "back";  // AC Back
      default: return "";
    }
  }

  // ---------------------------------------------------------------- report handlers

  // nkeys is the number of key-code slots available (max 6 are tracked).
  void handle_keyboard(uint8_t mods, const uint8_t *keys, size_t nkeys, const char *hex) {
    if (nkeys > 6) nkeys = 6;

    bool any_key = false;
    for (size_t i = 0; i < nkeys; i++) {
      uint8_t k = keys[i];
      if (k <= 0x03) continue;  // 0 = none, 1..3 = rollover / error codes
      any_key = true;

      bool already_down = false;
      for (int j = 0; j < 6; j++) {
        if (prev_keys_[j] == k) already_down = true;
      }
      if (already_down) continue;

      // Caps Lock (0x39) is a toggle key - the dongle just reports it like any other key, it's
      // up to us to flip our own on/off state on each new press.
      if (k == 0x39) caps_lock_active_ = !caps_lock_active_;

      // Left Shift (bit 0x02) or Right Shift (bit 0x20) per the HID boot-keyboard modifier
      // byte layout.
      bool shift = (mods & 0x22) != 0;
      bool letters_upper = shift != caps_lock_active_;  // Shift temporarily inverts Caps Lock
      std::string name = keyboard_name(k, shift, letters_upper);
      if (!name.empty()) {
        handle_keypress(name, hex);
      } else {
        char disp[24];
        snprintf(disp, sizeof(disp), "keyboard_0x%02X", k);
        handle_keypress("unknown", disp, hex);
      }
    }

    // Modifier-only press (e.g. Shift on its own) - not mapped to anything meaningful for a
    // remote, but still surfaced as "unknown" so it shows up on the hex sensor.
    if (!any_key && mods != 0 && mods != prev_mods_) {
      char disp[16];
      snprintf(disp, sizeof(disp), "modifier_0x%02X", mods);
      handle_keypress("unknown", disp, hex);
    }

    memset(prev_keys_, 0, sizeof(prev_keys_));
    for (size_t i = 0; i < nkeys; i++) prev_keys_[i] = keys[i];
    prev_mods_ = mods;
  }

  // Report ID 3: [id, usage_lo, usage_hi]; usage 0 = released
  void handle_consumer(const uint8_t *data, const char *hex) {
    uint16_t usage = (uint16_t) data[1] | ((uint16_t) data[2] << 8);
    if (usage != prev_consumer_) {
      if (usage == 0) {
        // Released - stop any firmware-driven repeat. No event fires for the release itself,
        // matching the previous behaviour for every other key on this page.
        held_key_ = RepeatKey::NONE;
      } else if (usage == 0x00E9 || usage == 0x00EA) {
        // Volume up/down: start (or restart, if switching from the other volume key) the
        // hold-to-repeat ramp handled by the "volume_repeat" interval in setup().
        held_key_ = (usage == 0x00E9) ? RepeatKey::VOLUME_UP : RepeatKey::VOLUME_DOWN;
        uint32_t now = esphome::millis();
        held_since_ms_ = now ? now : 1;
        handle_keypress(usage == 0x00E9 ? "volume_up" : "volume_down", hex);
      } else {
        held_key_ = RepeatKey::NONE;
        std::string name = consumer_name(usage);
        if (!name.empty()) {
          handle_keypress(name, hex);
        } else {
          char disp[24];
          snprintf(disp, sizeof(disp), "consumer_0x%04X", usage);
          handle_keypress("unknown", disp, hex);
        }
      }
    }
    prev_consumer_ = usage;
  }

  // Report ID 2: [id, buttons, dx, dy, wheel]; wheel is what the remote labels TRK+/TRK-
  void handle_mouse(const uint8_t *data, size_t len, const char *hex) {
    if (len >= 4 && (data[2] != 0 || data[3] != 0)) note_motion();

    uint8_t buttons = data[1];
    uint8_t newly_pressed = buttons & (uint8_t) ~prev_buttons_;
    prev_buttons_ = buttons;

    // In gyro mode these remotes send their OK and Back buttons as a left/right click; report
    // them as "ok"/"back" so automations see the same events as in keyboard mode. The middle
    // button has no keyboard-mode equivalent, so it keeps its own name (remote #4, G23 Pro).
    if (newly_pressed & 0x01) handle_keypress("ok", hex);
    if (newly_pressed & 0x02) handle_keypress("back", hex);
    if (newly_pressed & 0x04) handle_keypress("mouse_middle", hex);

    if (len == 5) {
      int8_t wheel = (int8_t) data[4];
      if (wheel > 0) handle_keypress("trk_plus", hex);
      else if (wheel < 0) handle_keypress("trk_minus", hex);
    }
    // dx / dy (data[2], data[3]) are pointer movement and are not forwarded.
  }

  // Report ID 4: [id, bitmask] - HID System Control page, confirmed on the third remote for
  // its Power button (bit 0x01). Only one bit is confirmed so far; anything else shows up as
  // "unknown" with its raw value rather than being silently dropped, same pattern as every
  // other page here.
  void handle_system_control(const uint8_t *data, const char *hex) {
    uint8_t state = data[1];
    if (!this->sysctrl_synced_) {
      // Some dongles replay their last latched System Control state as soon as the host
      // re-opens the interface - which happens on every reboot/reflash, not just a real
      // physical press. Without this, that replay was firing a bogus "power" event even
      // though nothing was touched. Treat the first report after each attach as a sync:
      // record it, but never fire an event from it.
      this->sysctrl_synced_ = true;
      prev_sysctrl_ = state;
      return;
    }
    if (state != prev_sysctrl_) {
      if (state == 0) {
        // Released - no event, matching every other key on this device.
      } else if (state == 0x01) {
        handle_keypress("power", hex);
      } else {
        char disp[24];
        snprintf(disp, sizeof(disp), "sysctrl_0x%02X", state);
        handle_keypress("unknown", disp, hex);
      }
    }
    prev_sysctrl_ = state;
  }

  void parse_report(hid_host_device_handle_t handle, const uint8_t *data, size_t len) {
    // Fast path: pure pointer movement (gyro mode) - no buttons, no wheel. These arrive
    // 60-100 times a second, so they are not formatted or logged; that would saturate the
    // UART and stall this task. They only feed the gyro-active timer.
    if (len == 5 && data[0] == 0x02 && data[1] == 0 && data[4] == 0) {
      prev_buttons_ = 0;  // buttons all released
      if (data[2] != 0 || data[3] != 0) note_motion();
      ESP_LOGV(TAG, "pointer dx=%d dy=%d", (int8_t) data[2], (int8_t) data[3]);
      return;
    }

    // Same idea, but for dongles (confirmed: a third remote) that send gyro/pointer motion
    // on report ID 3 instead of 2, with a simpler layout - no buttons/wheel bytes at all,
    // just [id, dx, dy, 0, 0]. Distinct from that remote's own volume/media reports, which
    // also use ID 3 but are only 3-4 bytes long (see the consumer-page branch below) - this
    // is always 5, so length alone tells them apart. No button press has been seen yet on
    // this remote's motion channel, so (for now) this only drives the gyro-active timer,
    // same as idle ID-2 motion always has.
    if (len == 5 && data[0] == 0x03 && data[3] == 0 && data[4] == 0) {
      // Buttons byte (data[3]) is 0, i.e. released - must reset prev_buttons_ here, same as
      // the ID-2 fast path above. Without this, a button-release report never reaches
      // handle_mouse() (it's caught by this early return instead), so prev_buttons_ from the
      // remapped OK-button branch below never clears back to 0 - the next real press then
      // reads as "already held" (no 0->1 edge) and silently fails to fire. Found by exactly
      // that symptom: one "ok" event on the very first press after boot, then nothing.
      prev_buttons_ = 0;
      if (data[1] != 0 || data[2] != 0) note_motion();
      ESP_LOGV(TAG, "pointer(id3) dx=%d dy=%d", (int8_t) data[1], (int8_t) data[2]);
      return;
    }

    char hex_buf[3 * 64 + 1] = {0};
    int pos = 0;
    for (size_t i = 0; i < len && pos < (int) sizeof(hex_buf) - 3; i++) {
      pos += snprintf(hex_buf + pos, sizeof(hex_buf) - pos, "%02X ", data[i]);
    }
    if (pos > 0) hex_buf[pos - 1] = '\0';  // drop trailing space

    if (LOG_RAW_REPORTS) {
      ESP_LOGI(TAG, "RAW [DEV: %p | LEN: %d]: %s", handle, (int) len, hex_buf);
    }

    if (len == 8) {
      // Plain boot-protocol keyboard, no report ID: [mods, reserved, key1..key6]
      handle_keyboard(data[0], &data[2], 6, hex_buf);
    } else if (data[0] == 0x01 && len >= 9) {
      // Keyboard with report ID: [id, mods, reserved, key1..key6]
      handle_keyboard(data[1], &data[3], len - 3, hex_buf);
    } else if (data[0] == 0x01 && len >= 3 && len < 9) {
      // Some dongles (confirmed: a third remote) reuse report ID 1 - normally the keyboard
      // report above - for consumer-page usages (volume/media keys) instead of giving them
      // their own ID, using the same [id, usage_lo, usage_hi, padding...] layout as the
      // report-ID-3 case below. Safe to tell apart purely by length: a real ID-tagged
      // keyboard report is always >= 9 bytes (mods + reserved + 6 key slots), this never is.
      handle_consumer(data, hex_buf);
    } else if (data[0] == 0x02 && (len == 4 || len == 5)) {
      handle_mouse(data, len, hex_buf);
    } else if (data[0] == 0x02 && len >= 9) {
      // The same third remote's D-pad/Page Up/Page Down send keyboard-page codes on
      // report ID 2 - normally this device's mouse report above - instead of ID 1, using
      // the same [id, mods, reserved, key1..key6] layout as that branch. Safe to tell apart
      // purely by length: this device's own mouse/gyro report is always 4 or 5 bytes, never
      // anywhere near 9.
      handle_keyboard(data[1], &data[3], len - 3, hex_buf);
    } else if (data[0] == 0x03 && (len == 3 || len == 4)) {
      // Some dongles (confirmed: at least one newer remote) pad this report to 4 bytes
      // instead of the strict 3-byte [id, usage_lo, usage_hi] this was first written
      // against - handle_consumer() only ever reads data[1]/data[2], so the extra
      // trailing padding byte is simply ignored. Deliberately NOT len >= 3 - a third
      // remote's ID-3 gyro/motion report (see the fast path above) is 5 bytes with a
      // completely different meaning, and must never reach this branch.
      handle_consumer(data, hex_buf);
    } else if (data[0] == 0x03 && len == 5) {
      // The same third remote's OK button (and presumably right/middle-click, if it has
      // them) rides this same ID-3 motion channel rather than a separate report - the fast
      // path above only handles the "nothing pressed" case. Its buttons byte is at data[3],
      // not data[1] like the ID-2 mouse shape handle_mouse() expects, so re-map into that
      // field order: [id, buttons, dx, dy, wheel] = [data0, data3, data1, data2, data4].
      uint8_t remapped[5] = {data[0], data[3], data[1], data[2], data[4]};
      handle_mouse(remapped, 5, hex_buf);
    } else if ((data[0] == 0x04 || data[0] == 0x05) && len == 2) {
      // Report ID 4: confirmed on the third remote. Report ID 5: confirmed on the second -
      // same [id, bitmask] System Control page shape, just a different ID. Sharing one
      // handler (and its prev_sysctrl_ state) is safe since only one dongle is ever
      // connected at a time.
      handle_system_control(data, hex_buf);
    } else {
      // Anything we don't recognise still shows up instead of being dropped,
      // except all-zero payloads, which are just releases.
      bool any_set = false;
      for (size_t i = 1; i < len; i++) {
        if (data[i] != 0) any_set = true;
      }
      if (!any_set) return;
      char disp[24];
      snprintf(disp, sizeof(disp), "report_id_0x%02X", data[0]);
      handle_keypress("unknown", disp, hex_buf);
    }
  }

  // ---------------------------------------------------------------- USB plumbing

  static void usb_lib_task(void *arg) {
    while (true) {
      uint32_t event_flags = 0;
      esp_err_t err = usb_host_lib_handle_events(pdMS_TO_TICKS(10), &event_flags);
      if (err == ESP_OK || err == ESP_ERR_TIMEOUT || err == ESP_ERR_INVALID_STATE) {
        vTaskDelay(pdMS_TO_TICKS(10));
        continue;
      }
      ESP_LOGW(TAG, "usb_host_lib_handle_events status: 0x%x", err);
      vTaskDelay(pdMS_TO_TICKS(20));
    }
  }

  static void hid_host_interface_callback(hid_host_device_handle_t hid_device_handle,
                                          const hid_host_interface_event_t event,
                                          void *arg) {
    auto *instance = static_cast<WharpRemoteComponent *>(arg);

    switch (event) {
      case HID_HOST_INTERFACE_EVENT_INPUT_REPORT: {
        uint8_t data[64] = {0};
        size_t data_length = 0;
        esp_err_t err = hid_host_device_get_raw_input_report_data(hid_device_handle, data, sizeof(data), &data_length);
        if (err != ESP_OK || data_length == 0) return;
        instance->parse_report(hid_device_handle, data, data_length);
        break;
      }
      case HID_HOST_INTERFACE_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "HID Interface detached Handle: %p", hid_device_handle);
        hid_host_device_close(hid_device_handle);
        instance->sysctrl_synced_ = false;  // re-sync (don't fire) on the next attach
        // Runs on the HID background task, not the main loop - defer() the light update,
        // same reasoning as everywhere else this code touches status_light.
        instance->defer([instance]() {
          instance->dongle_attached_ = false;
          instance->update_status_light();
        });
        break;
      case HID_HOST_INTERFACE_EVENT_TRANSFER_ERROR:
        ESP_LOGW(TAG, "HID transfer error on Handle: %p", hid_device_handle);
        break;
      default:
        break;
    }
  }

  static void hid_host_device_event_cb(hid_host_device_handle_t hid_device_handle,
                                       const hid_host_driver_event_t event,
                                       void *arg) {
    auto *instance = static_cast<WharpRemoteComponent *>(arg);
    if (event != HID_HOST_DRIVER_EVENT_CONNECTED) return;

    ESP_LOGI(TAG, "HID Interface attached Handle: %p", hid_device_handle);

    hid_host_dev_info_t info;
    if (hid_host_get_device_info(hid_device_handle, &info) == ESP_OK) {
      ESP_LOGI(TAG, "VID:PID %04X:%04X", info.VID, info.PID);
    }
    hid_host_dev_params_t params;
    if (hid_host_device_get_params(hid_device_handle, &params) == ESP_OK) {
      ESP_LOGI(TAG, "Handle %p: iface=%d subclass=%d proto=%d", hid_device_handle, params.iface_num,
               params.sub_class, params.proto);
    }

    hid_host_device_config_t dev_config = {
        .callback = WharpRemoteComponent::hid_host_interface_callback,
        .callback_arg = instance
    };

    esp_err_t err = hid_host_device_open(hid_device_handle, &dev_config);
    if (err == ESP_OK) {
      hid_host_device_start(hid_device_handle);
      ESP_LOGI(TAG, "Opened & Started Handle: %p", hid_device_handle);

      // Some composite HID dongles only start sending input reports once the host has
      // explicitly sent these two class requests - a normal OS HID class driver (e.g.
      // Windows) always sends them during enumeration, but this driver otherwise never
      // does. Harmless if the device doesn't need them; a STALL/error here is fine to
      // ignore, it just means the device didn't implement that optional request.
      esp_err_t proto_err = hid_class_request_set_protocol(hid_device_handle, HID_REPORT_PROTOCOL_REPORT);
      esp_err_t idle_err = hid_class_request_set_idle(hid_device_handle, 0, 0);
      ESP_LOGI(TAG, "Handle %p: Set_Protocol(Report)=0x%x Set_Idle(0)=0x%x", hid_device_handle, proto_err, idle_err);

      // Runs on the HID background task, not the main loop - defer() the light update,
      // same reasoning as everywhere else this code touches status_light.
      instance->defer([instance]() {
        instance->dongle_attached_ = true;
        instance->update_status_light();
      });
    } else {
      ESP_LOGW(TAG, "Failed to open Handle: %p (0x%x)", hid_device_handle, err);
    }
  }
};

// Set once, in wharp-core.yaml's on_boot lambda, to the single running instance. Optional
// WHARP packages that need to reach it - wharp-status-light.yaml, to wire up
// status_light above, for example - do so through this pointer in their own on_boot
// lambda, so wharp-core.yaml never needs to know which optional packages are in use.
inline WharpRemoteComponent *global_wharp_remote = nullptr;
