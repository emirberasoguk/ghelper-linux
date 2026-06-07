#ifndef GHELPER_CORE_H
#define GHELPER_CORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

// Hardware Paths
#define PATH_FAN_POLICY "/sys/devices/platform/asus-nb-wmi/throttle_thermal_policy"
#define PATH_BATTERY_LIMIT "/sys/class/power_supply/BAT1/charge_control_end_threshold"
#define PATH_KBD_BRIGHTNESS "/sys/class/leds/asus::kbd_backlight/brightness"

// Fan Modes
#define FAN_MODE_BALANCED 0
#define FAN_MODE_TURBO 1
#define FAN_MODE_SILENT 2

// Function Prototypes
// Returns 0 on success, -1 on failure.

// Core File Operations
int write_int_to_file(const char *path, int value);
int read_int_from_file(const char *path, int *value);

// Fan Control
int gh_set_fan_mode(int mode);
int gh_get_fan_mode(int *mode);

// Battery Charge Limit
int gh_set_battery_limit(int limit);
int gh_get_battery_limit(int *limit);

// Keyboard Backlight
int gh_set_kbd_brightness(int brightness);
int gh_get_kbd_brightness(int *brightness);

#endif // GHELPER_CORE_H
