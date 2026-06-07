#include "ghelper_core.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Helper: Write integer to file path
int write_int_to_file(const char *path, int value) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Error opening file for writing");
        return -1;
    }

    char buffer[16];
    int len = snprintf(buffer, sizeof(buffer), "%d\n", value);
    if (len < 0) {
        close(fd);
        return -1;
    }

    ssize_t written = write(fd, buffer, len);
    close(fd);

    if (written != len) {
        perror("Error writing to file");
        return -1;
    }
    return 0;
}

// Helper: Read integer from file path
int read_int_from_file(const char *path, int *value) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file for reading");
        return -1;
    }

    char buffer[16];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);

    if (bytes_read < 0) {
        perror("Error reading file");
        return -1;
    }

    buffer[bytes_read] = '\0';
    *value = atoi(buffer);
    return 0;
}

// Set Fan Mode (0: Balanced, 1: Turbo, 2: Silent)
int gh_set_fan_mode(int mode) {
    if (mode < 0 || mode > 2) {
        fprintf(stderr, "Invalid fan mode: %d\n", mode);
        return -1;
    }
    return write_int_to_file(PATH_FAN_POLICY, mode);
}

// Get Fan Mode
int gh_get_fan_mode(int *mode) {
    return read_int_from_file(PATH_FAN_POLICY, mode);
}

// Set Battery Charge Limit (e.g. 60, 80, 100)
int gh_set_battery_limit(int limit) {
    if (limit < 0 || limit > 100) {
        fprintf(stderr, "Invalid battery limit: %d\n", limit);
        return -1;
    }
    return write_int_to_file(PATH_BATTERY_LIMIT, limit);
}

// Get Battery Charge Limit
int gh_get_battery_limit(int *limit) {
    return read_int_from_file(PATH_BATTERY_LIMIT, limit);
}

// Set Keyboard Brightness
int gh_set_kbd_brightness(int brightness) {
    if (brightness < 0 || brightness > 3) { 
         fprintf(stderr, "Invalid brightness: %d\n", brightness);
         return -1;
    }
    return write_int_to_file(PATH_KBD_BRIGHTNESS, brightness);
}

// Get Keyboard Brightness
int gh_get_kbd_brightness(int *brightness) {
    return read_int_from_file(PATH_KBD_BRIGHTNESS, brightness);
}
