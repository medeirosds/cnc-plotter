# CNC Plotter Firmware

Embedded Linux firmware for a two-axis CNC plotter that reads G-code and draws
on a surface using stepper motors and a pen-lift servo. An OLED displays the
current status and execution progress.

This project was developed for **Techniques in Programming for Embedded
Systems II** (*Técnicas de Programação para Sistemas Embarcados II*), taught by
**Professor Francisco Helder Cândido**.

## Features

- Reads a G-code file supplied on the command line.
- Controls the X and Y axes with 28BYJ-48 stepper motors and ULN2003 drivers.
- Raises and lowers the pen using a PWM-controlled servo.
- Displays execution status and progress on an I2C OLED.
- Cross-compiles to a 32-bit ARM Linux executable.

## Hardware and configuration

Default pin assignments and peripheral settings are in
[`firmware/config.h`](firmware/config.h). The configuration targets an
AM335x-style GPIO layout. Check that the pin mapping, PWM device, I2C bus, and
OLED address match your board before running the firmware.

| Component | Default configuration |
| --- | --- |
| X/Y motors | 28BYJ-48 stepper motors with ULN2003 drivers |
| Pen lift | Servo on PWM chip 0, channel 0 |
| Display | I2C OLED at `/dev/i2c-2`, address `0x3C` |
| GPIO | Linux GPIO sysfs interface |
| Motion calibration | 100 steps/mm on each axis |

Calibrate the mechanics and servo travel for your machine before drawing.
Position is tracked in software; the firmware does not use physical homing
sensors.

## Build

You need GNU Make and an ARM hard-float Linux cross-compiler compatible with
your target system. The Makefile has a machine-specific Buildroot compiler
path as its default. Override it with your compiler's path:

```sh
make CC=/path/to/arm-buildroot-linux-gnueabihf-gcc
```

For example, if the cross-compiler is on your `PATH`:

```sh
make CC=arm-linux-gnueabihf-gcc
```

The build produces `build/cnc_plotter`. Remove generated build files with:

```sh
make clean
```

## Run

Copy the executable and a G-code file to the target board, then run:

```sh
./build/cnc_plotter examples/helder.gcode
```

The process needs permission to access the configured GPIO, PWM, and I2C
devices. Make sure the required Linux interfaces are enabled and available on
the target.

## Supported G-code

| Command | Behavior |
| --- | --- |
| `G0` | Rapid XY move |
| `G1` | XY move using the current feed-derived step delay |
| `G90` | Use absolute coordinates |
| `G91` | Use relative coordinates |
| `G28` | Return to the software-tracked XY origin and raise the pen |
| `M2`, `M30` | End file execution |
| `X`, `Y` | XY coordinates in millimeters |
| `Z` | Pen control: zero or below lowers it; above zero raises it |
| `F` | Feed value used to estimate the `G1` step delay |

This is not a complete G-code implementation. Commands outside this subset are
not executed. `G28` returns to the software origin; it does not find a physical
home position.

## Project structure

| Path | Contents |
| --- | --- |
| `firmware/` | Firmware C sources, headers, and hardware configuration |
| `examples/` | G-code examples for the plotter |
| `build/` | Generated executable and object files; created by `make` and ignored by Git |
| `Makefile` | Cross-compilation and cleanup targets |
| `README.md` | Project overview, hardware notes, build/run instructions, and folder guide |
| `.gitignore` | Excludes generated build output from Git |

### Firmware modules

| File | Purpose |
| --- | --- |
| `firmware/main.c` | Startup, G-code argument handling, and shutdown |
| `firmware/gcode.c`, `firmware/gcode.h` | G-code parsing and execution |
| `firmware/stepper.c`, `firmware/stepper.h` | X/Y stepper sequencing and movement |
| `firmware/servo.c`, `firmware/servo.h` | Pen servo PWM control |
| `firmware/gpio.c`, `firmware/gpio.h` | GPIO sysfs access |
| `firmware/oled.c`, `firmware/oled.h` | OLED initialization and text output |
| `firmware/config.h` | Hardware pins, paths, and motion calibration |

Commit the `firmware/` sources, `examples/` G-code files, Makefile, and README.
Do not commit generated object files or executables; `.gitignore` excludes the
`build/` directory.
