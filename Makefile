# Cross-compiler used to produce an ARM Linux executable for the target board.
CC = $(HOME)/ComputerEngine/Class/S4/TPSEII/LAB/PRATICA_5/buildroot/output/host/opt/ext-toolchain/bin/arm-buildroot-linux-gnueabihf-gcc

CFLAGS = -O2 -Wall -Wextra -std=gnu99 -D_DEFAULT_SOURCE

SRCS = firmware/main.c firmware/gpio.c firmware/stepper.c firmware/servo.c \
       firmware/oled.c firmware/gcode.c
OBJS = $(patsubst firmware/%.c,build/%.o,$(SRCS))
TARGET = build/cnc_plotter

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

build/%.o: firmware/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
