# Mazerunner Core for VN34

The [VN34 profile](config-robot-vn34.h) uses the Basic C board. A single forward receiver feeds both front channels. Press and release S2 to confirm a run. Resetting VN34 clears the maze map.

See the [VN34 assembly guide](../../docs/assembly.md) for wiring, calibration and the first run. The [upstream notes](../README-upstream.md) describe stock UKMARSbot controls.

## Setup

Use [bench](../bench/bench.ino) to measure encoder counts and check sensor channels before tuning the controller. Mazerunner Core focuses on maze running, with routines for sensor calibration and turn adjustment. The older ukmarsbot-mazerunner project includes additional setup utilities.

## Functions

- **Maze search.** The robot explores from the start to the goal and returns. Later passes may use a shorter route as the map improves. The solver does not automatically accelerate through known sections or increase speed on later passes.
- **Wall following.** The stock routine follows a left wall until stopped. A rectangular test track gives repeated turns for comparing entry and exit settings in each direction. Both wall following and maze search use the same motion and turn routines.

## Serial connection

The command interface supports USB and a Bluetooth serial adapter. A wireless connection avoids cable drag and the processor reset that can occur when opening USB serial. For the stock HC-05 or HC-06 option, verify the pin order before plugging into a V1.1 or later board. V1.0 requires a modified port and an adapter. The VN34 parts list assumes USB.

## Stock firmware reference

The [original operating notes](https://github.com/ukmars/mazerunner-core/blob/92fb779794c7fced5959f151efea359dac9a37e6/mazerunner-core/README.MD) describe selecting a function with the DIP switches, resetting the processor and pressing the user button. On builds with optical start, the LED flashes while waiting for the front sensors to be covered briefly. The original notes also describe holding the button through reset until the LED flashes to clear a stored map. VN34 uses the startup behaviour described above.
