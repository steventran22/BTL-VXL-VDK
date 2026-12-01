# BTL-VXL-VDK

STM32F103RB traffic-light controller project. The firmware now has three operating modes: automatic, manual, and timing adjustment.

## Modes

- **Automatic:** Route 1 green → route 1 yellow → all-red clearance → route 2 green → route 2 yellow → all-red clearance → repeat.
- **Manual:** D7 requests the other route. The system enters all-red for the configured red-clearance interval before enabling the requested green.
- **Tuning:** all signals remain red. D8 cycles GREEN/YELLOW/RED duration; D9/D10 change the selected duration from 1 to 60 seconds.

The scheduler runs one persistent 10 ms application task. Mode changes clear all software timers and reinitialize the selected mode rather than adding/removing mode-specific tasks. Every signal update first turns off both greens, then applies red/yellow, and only then enables a requested green. A dual-green request is converted to all-red.

## Build and flash

1. Open `TrafficLight_BTL/` in STM32CubeIDE.
2. Select the STM32F103RB target and build the Debug or Release configuration.
3. Connect the Nucleo board by USB, select the ST-LINK debug configuration, and use **Run** or **Debug** to flash.
4. Verify the LCD, signal, and button connections against the actual hardware before the live demonstration.

The Arm GNU toolchain/STM32CubeIDE is required for the embedded build. A hardware integration/long-run test still needs to be performed on the actual board.

## Host-side FSM test

With GCC available, run from the project directory:

```powershell
cd TrafficLight_BTL
gcc -std=c99 -Wall -Wextra -Werror -ICore\Inc tests\fsm_test.c Core\Src\global.c Core\Src\fsm.c Core\Src\fsm_automatic.c Core\Src\fsm_manual.c Core\Src\fsm_tuning.c Core\Src\software_timer.c -o tests\fsm_test.exe
.\tests\fsm_test.exe
```

## Report

The requested report sections (2.1, 2.2, 2.3, 3.4, and 3.5) are in [`docs/REPORT_SECTIONS.md`](docs/REPORT_SECTIONS.md). A course template was not present in the repository, so this is source content to transfer into the required template before exporting PDF.
