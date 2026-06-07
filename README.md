# ghelper-linux

A lightweight, C-based system utility for ASUS ROG and TUF laptops running Linux. Inspired by the popular ASUS G-Helper tool on Windows, this utility provides control over fan modes, battery charge limits, and keyboard backlight brightness.

It includes both a command-line interface (CLI) and a GTK4-based graphical user interface (GUI).

---

## Features

- **Fan Thermal Policy Control**: Switch between **Balanced**, **Turbo**, and **Silent** modes.
- **Battery Charge Limit**: Set battery charging thresholds (e.g., 60%, 80%, or 100%) to prolong battery lifespan.
- **Keyboard Backlight**: Adjust the keyboard brightness (levels 0 to 3).
- **Dual Interfaces**:
  - `ghelper`: Command-line tool.
  - `ghelper-gui`: GTK4-based graphical interface.

---

## Prerequisites

- Modern Linux distribution with kernel `asus-wmi` / `asus-nb-wmi` platform driver support.
- Root privileges (`sudo`) to write settings to `/sys/` interface.
- **GTK4** packages installed (only if building the GUI version).

---

## Compilation

Clone the repository and compile using `make`:

### 1. Build CLI Tool (Default)
```bash
make cli
```
This produces the `./ghelper` executable.

### 2. Build GUI Tool
```bash
make gui
```
*(Requires `gtk4` development libraries installed)*. This produces the `./ghelper-gui` executable.

### 3. Clean Build Files
```bash
make clean
```

---

## Usage

Since hardware settings in Linux require root access, run the tools with `sudo`.

### Command Line Interface (CLI)

```bash
# View help
./ghelper -h

# View current hardware status
sudo ./ghelper -s

# Set fan mode to Balanced (0), Turbo (1), or Silent (2)
sudo ./ghelper -f 1

# Set battery charging limit to 80%
sudo ./ghelper -b 80

# Set keyboard brightness to max (3)
sudo ./ghelper -k 3
```

### Graphical User Interface (GUI)

Launch the GTK4 application:
```bash
sudo ./ghelper-gui
```

---

## Configuration Paths
The utility writes directly to the following kernel driver sysfs attributes:
- **Fan Policy**: `/sys/devices/platform/asus-nb-wmi/throttle_thermal_policy`
- **Battery Threshold**: `/sys/class/power_supply/BAT1/charge_control_end_threshold`
- **Keyboard Backlight**: `/sys/class/leds/asus::kbd_backlight/brightness`

---

## License

This project is open-source and available under the [MIT License](LICENSE).
