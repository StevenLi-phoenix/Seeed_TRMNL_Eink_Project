#ifndef CONFIG_H
#define CONFIG_H

#define FW_MAJOR_VERSION 1
#define FW_MINOR_VERSION 7
// 1.7.2 (fork): no refresh timestamp in the bottom-right corner; the server
// draws the time (top left, local timezone). From upstream usetrmnl/firmware:
// #945 (OTA waits for the first byte), #833 (no crash logging without memory).
// 1.7.1 (fork): security - TLS server certificates verified against the
// embedded Mozilla CA bundle (was setInsecure), OTA only from https on the
// API_BASE_URL host, recovery portal can't reset/repoint the device, bounded
// server-string and BMP buffers, patched ArduinoJson/ESPAsyncWebServer/PNGdec.
// 1.7.0 (fork): battery protection + fast cadence — boot-loop guard
// (RTC_NOINIT counter, exponential backoff without WiFi), deep-discharge
// guard (no WiFi below BATTERY_CRITICAL_V, one-time "battery empty" screen),
// anti-ghosting FULL refresh by age (~30 min) instead of every 8th update.
// The server sends 60 s refresh rates to >= 1.7.0 on external power.
// (1.6.9: WiFi recovery portal + timestamps; 1.6.8: display.lishuyu.app +
// real partial refresh.)
#define FW_PATCH_VERSION 2

// Helper macros for stringification
#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

#ifndef FW_VERSION_SUFFIX
#define FW_VERSION_SUFFIX ""
#endif

// Compile-time firmware version string
#define FW_VERSION_STRING TOSTRING(FW_MAJOR_VERSION) "." TOSTRING(FW_MINOR_VERSION) "." TOSTRING(FW_PATCH_VERSION) FW_VERSION_SUFFIX

#define LOG_MAX_NOTES_NUMBER 10

#define PREFERENCES_API_KEY "api_key"
#define PREFERENCES_API_KEY_DEFAULT ""
#define PREFERENCES_API_URL "api_url"
#define PREFERENCES_FRIENDLY_ID "friendly_id"
#define PREFERENCES_FRIENDLY_ID_DEFAULT ""
#define PREFERENCES_SLEEP_TIME_KEY "refresh_rate"
#define PREFERENCES_LOG_KEY "log_"
#define PREFERENCES_LOG_BUFFER_HEAD_KEY "log_head"
#define PREFERENCES_LOG_ID_KEY "log_id"
#define PREFERENCES_DEVICE_REGISTERED_KEY "plugin"
#define PREFERENCES_SF_KEY "sf"
#define PREFERENCES_FILENAME_KEY "filename"
#define PREFERENCES_LAST_SLEEP_TIME "last_sleep"
#define PREFERENCES_CONNECT_API_RETRY_COUNT "retry_count"
#define PREFERENCES_CONNECT_WIFI_RETRY_COUNT "wifi_retry"

#define WIFI_CONNECTION_RSSI (-100)

#define DISPLAY_BMP_IMAGE_SIZE 48062 // in bytes - 62 bytes - header; 48000 bytes - bitmap (480*800 1bpp) / 8
#define DEFAULT_IMAGE_SIZE 48000
#define MAX_IMAGE_SIZE 90000 // largest compressed image we can receive
#define SLEEP_uS_TO_S_FACTOR 1000000           /* Conversion factor for micro seconds to seconds */
#define SLEEP_TIME_TO_SLEEP 900                /* Time ESP32 will go to sleep (in seconds) */
#define SLEEP_TIME_WHILE_NOT_CONNECTED 5       /* Time ESP32 will go to sleep (in seconds) */
#define SLEEP_TIME_WHILE_PLUGIN_NOT_ATTACHED 5 /* Time ESP32 will go to sleep (in seconds) */

#define MS_TO_S_FACTOR 1000                    /* Conversion factor for milliseconds to seconds */

enum API_CONNECT_RETRY_TIME // Time to sleep before trying to connect to the API (in seconds)
{
    API_FIRST_RETRY = 15,
    API_SECOND_RETRY = 30,
    API_THIRD_RETRY = 60
};

enum WIFI_CONNECT_RETRY_TIME // Time to sleep before trying to connect to the Wi-Fi (in seconds)
{
    WIFI_FIRST_RETRY = 60,
    WIFI_SECOND_RETRY = 180,
    WIFI_THIRD_RETRY = 300
};

// --- WiFi recovery mode (fork feature) ---
// Once the 60/180/300s fast retries are exhausted (retry count reaches the
// threshold), every wake opens the captive portal as a time-limited recovery
// hotspot instead of silently sleeping forever. Saved credentials are kept.
#define WIFI_RECOVERY_PORTAL_TIMEOUT_MS 300000UL // hotspot stays open 5 min per wake
#define WIFI_RECOVERY_PORTAL_RETRY_THRESHOLD 4   // matches wifiErrorDeepSleep()'s default branch
#define WIFI_RECOVERY_REDRAW_PCT_DELTA 5         // redraw recovery screen only when battery % moved this much
#define PREFERENCES_RECOVERY_DRAWN_PCT "rec_pct" // battery % shown on the last drawn recovery screen
// Estimated days a full battery survives the recovery duty cycle
// (per ~20 min: 5 min AP @ ~100 mA + connect retries + 15 min deep sleep
// → ~26 mA average → 1800 mAh / 26 mA ≈ 69 h). Rough figure for the screen.
#define BATTERY_RECOVERY_FULL_DAYS 3.0f

// --- Deep-discharge guard (fork feature, 1.7.0) ---
// The charger (ETA6003) is always enabled and VBUS can't be sensed, so the
// only protection is to stop using WiFi while the battery is low.
#define BATTERY_CRITICAL_V 3.40f             // below this: no WiFi, "battery empty" screen once, deep sleep
#define BATTERY_CRITICAL_HYSTERESIS_V 0.10f  // resume only at >= BATTERY_CRITICAL_V + this
#define BATTERY_INVALID_BELOW_V 2.50f        // readings below this are ADC garbage / no battery: ignored
#define BATTERY_CRITICAL_RECHECK_S 900       // deep sleep between re-checks while critical
#define PREFERENCES_BATTERY_CRITICAL "batt_crit" // NVS: guard holding and its screen already drawn

// Local timezone for on-screen timestamps (epoch/telemetry stays UTC)
#define TIME_GMT_OFFSET_SEC (8 * 3600) // UTC+8
#define TIME_DST_OFFSET_SEC 0

#if defined(BOARD_TRMNL)
#define PIN_INTERRUPT 2
#define DEVICE_MODEL "og"
#elif defined(BOARD_WAVESHARE_ESP32_DRIVER)
#define PIN_INTERRUPT 33
#define DEVICE_MODEL "waveshare"
#define FAKE_BATTERY_VOLTAGE
#elif defined(BOARD_SEEED_XIAO_ESP32C3)
#define DEVICE_MODEL "seeed_esp32c3"
#define PIN_INTERRUPT 9         //the boot button on the XIAO ESP32-C3, this button can't be used as wakeup source though
                                //because it's not in the RTC GPIO group. Instead, you can always use the reset button to
                                //wake up the device. Resetting WiFi configuration needs special routine - press reset button
                                //then press the boot button in less than 2 seconds, and hold it for 5 seconds.
#define FAKE_BATTERY_VOLTAGE
#elif defined(BOARD_SEEED_XIAO_ESP32S3)
#define DEVICE_MODEL "seeed_esp32s3"
#define PIN_INTERRUPT 0         //the boot button on the XIAO ESP32-S3, this button works as regular wakeup button
#define FAKE_BATTERY_VOLTAGE
#elif defined(BOARD_XIAO_EPAPER_DISPLAY)
#define DEVICE_MODEL "xiao_epaper_display"
#define PIN_INTERRUPT 5         //with silkscreen "KEY3"
#define PIN_VBAT_SWITCH 6       //load switch enable pin for battery voltage measurement
#define VBAT_SWITCH_LEVEL HIGH  //load switch enable pin active level
#elif defined(BOARD_SEEED_RETERMINAL_E1001)
#define DEVICE_MODEL "reTerminal E1001"
#define PIN_INTERRUPT 3         //the green button
#define PIN_VBAT_SWITCH 21      //load switch enable pin for battery voltage measurement
#define VBAT_SWITCH_LEVEL HIGH  //load switch enable pin active level
#endif

#if defined(BOARD_XIAO_EPAPER_DISPLAY) || defined(BOARD_SEEED_RETERMINAL_E1001)
#define PIN_BATTERY 1
#else
#define PIN_BATTERY 3
#endif

// #define FAKE_BATTERY_VOLTAGE // Uncomment to report 4.2V instead of reading ADC

#define BUTTON_HOLD_TIME 5000
#define BUTTON_MEDIUM_HOLD_TIME 1000
#define BUTTON_SOFT_RESET_TIME 15000

#define SERVER_MAX_RETRIES 3

#define API_BASE_URL "https://display.lishuyu.app"

#endif
