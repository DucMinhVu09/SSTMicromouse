# Mazerunner Core 0.2.0

These notes describe the [UKMARS release](https://github.com/ukmars/mazerunner-core/tree/92fb779794c7fced5959f151efea359dac9a37e6). For VN34, follow the [assembly and calibration guide](../docs/assembly.md). VN34 uses S2 for start confirmation and clears its map on reset.

## Hardware and operation

UKMARS ran this release on a stock UKMARSbot in competition on 7 October 2023. That robot used the standard platform. Each build needs its own encoder and sensor calibration.

The firmware targets an Arduino Nano with a Basic or Advanced wall sensor board. It supports maze searches to the centre and back, wall following, sensor calibration and serial commands.

## Build and configuration

- In Arduino IDE, open [mazerunner-core.ino](mazerunner-core/mazerunner-core.ino). The IDE loads the other files in the sketch directory.
- For PlatformIO, use the upstream project and the [UKMARS setup guide for VS Code on Windows](https://ukmars.org/resources/platformio-vscode-windows/).
- Select a robot profile in [config.h](mazerunner-core/config.h). For another robot, copy an existing profile and set the gear ratio, wheel diameter and wheel spacing. Check the board pin assignments in [config-ukmarsbot.h](mazerunner-core/config-ukmarsbot.h), particularly when switching from a four-emitter board.
- Measure encoder resolution and sensor response with a separate test sketch. UKMARS provides examples in Mazerunner and ukmarsbot-test. VN34 includes [bench](bench/bench.ino).
- Turn each wheel forward by hand. If its count decreases, reverse that encoder's polarity. If a forward command drives a wheel backward, correct the corresponding motor polarity.

## Stock UKMARSbot controls

Set all DIP switches to zero, toward the rear. Open the serial monitor at 115200 baud and send `?` followed by Return. On the stock firmware, most functions start with a button press followed by covering and uncovering the front sensor. Calibrate the sensors before using this trigger.

The front-left serial port on V1.1 and later supports HC-05 and HC-06 adapters. Check the module's pin order and default baud rate. V1.0 requires an adapter and changes to the port.

## Maintenance

Back up local profiles before replacing source files. See the [upstream issues](https://github.com/ukmars/mazerunner-core/issues) and [code review](https://github.com/ukmars/mazerunner-core/tree/92fb779794c7fced5959f151efea359dac9a37e6/review) for implementation notes and known issues.
