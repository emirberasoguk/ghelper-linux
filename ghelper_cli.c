#include "ghelper_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

void print_status() {
    int fan_mode, bat_limit, kbd_bright;

    if (gh_get_fan_mode(&fan_mode) == 0) {
        printf("Fan Mode: %d (0: Balanced, 1: Turbo, 2: Silent)\n", fan_mode);
    } else {
        printf("Fan Mode: Error reading\n");
    }

    if (gh_get_battery_limit(&bat_limit) == 0) {
        printf("Battery Limit: %d%%\n", bat_limit);
    } else {
        printf("Battery Limit: Error reading (Check permissions or path)\n");
    }

    if (gh_get_kbd_brightness(&kbd_bright) == 0) {
        printf("Keyboard Brightness: %d\n", kbd_bright);
    } else {
        printf("Keyboard Brightness: Error reading\n");
    }
}

void print_usage(const char *prog_name) {
    printf("Usage: %s [options]\n", prog_name);
    printf("Options:\n");
    printf("  -f <0|1|2>    Set Fan Mode (0: Balanced, 1: Turbo, 2: Silent)\n");
    printf("  -b <limit>    Set Battery Charge Limit (e.g. 60, 80, 100)\n");
    printf("  -k <0-3>      Set Keyboard Brightness\n");
    printf("  -s            Show Current Status\n");
    printf("  -h            Show this help message\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int mode, limit, brightness;
    int action_taken = 0;

    if (geteuid() != 0) {
        fprintf(stderr, "Warning: This tool usually requires root privileges to modify hardware settings.\n");
        fprintf(stderr, "Please run with 'sudo' if you encounter permission errors.\n\n");
    }

    if (argc == 1) {
        print_usage(argv[0]);
        return 0;
    }

    while ((opt = getopt(argc, argv, "f:b:k:sh")) != -1) {
        switch (opt) {
            case 'f':
                mode = atoi(optarg);
                if (gh_set_fan_mode(mode) == 0) {
                    printf("Fan mode set to %d\n", mode);
                }
                action_taken = 1;
                break;
            case 'b':
                limit = atoi(optarg);
                if (gh_set_battery_limit(limit) == 0) {
                    printf("Battery limit set to %d%%\n", limit);
                }
                action_taken = 1;
                break;
            case 'k':
                brightness = atoi(optarg);
                if (gh_set_kbd_brightness(brightness) == 0) {
                    printf("Keyboard brightness set to %d\n", brightness);
                }
                action_taken = 1;
                break;
            case 's':
                print_status();
                action_taken = 1;
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    if (!action_taken) {
        print_usage(argv[0]);
    }

    return 0;
}
