CC = gcc
CFLAGS = -Wall -Wextra -O2
CLI_TARGET = ghelper
GUI_TARGET = ghelper-gui

.PHONY: all clean cli gui

all: cli

cli: ghelper_cli.c ghelper_core.c ghelper_core.h
	$(CC) $(CFLAGS) ghelper_cli.c ghelper_core.c -o $(CLI_TARGET)

gui: ghelper_gui.c ghelper_core.c ghelper_core.h
	@pkg-config --exists gtk4 || (echo "Error: GTK4 is required to build the GUI version." && exit 1)
	$(CC) $(CFLAGS) ghelper_gui.c ghelper_core.c -o $(GUI_TARGET) `pkg-config --cflags --libs gtk4`

clean:
	rm -f $(CLI_TARGET) $(GUI_TARGET)
