# stm32-baseline-template

STM32 template for constrained projects: low power, small
flash/RAM footprint. Bare-metal, CMake + arm-none-eabi-gcc.

## Structure

- `boards/<name>/` — one board = one untouched STM32CubeMX export. Never
  edit these files outside `USER CODE BEGIN/END` markers, so regenerating
  from CubeMX stays safe.
- `boards/<name>/bsp_<name>.c/.h` — hand-written adapter implementing
  `inc/bsp.h` for that board.
- `src/` — portable application code (`app`, `power`, `uart`, `log`). No
  vendor HAL dependency, only `bsp.h`.
- `lib/` — vendored third-party libraries (lwrb, lwprintf), pinned versions.

## Build

```sh
make build                              # BOARD=nucleo_f401re CONFIG=Debug
make BOARD=nucleo_f401re CONFIG=Release build
make size
make flash
make clean
```

## Adding a board

1. Generate the board in STM32CubeMX/CubeIDE, copy the output into
   `boards/<name>/`.
2. Write `boards/<name>/bsp_<name>.c/.h` implementing `inc/bsp.h`.
3. Add the sources/includes from `src/` and `lib/` in that board's
   `CMakeLists.txt` (see `boards/nucleo_f401re/CMakeLists.txt` for reference).
4. In `main.c`'s USER CODE markers, call `app_init()` (once) and `app_run()`
   (in the main loop).

## Notes

- Logging: `log_printf()` is non-blocking, backed by a ring-buffer UART
  driver (`src/uart`) and lwprintf. See the headers for details.
- Low power: `bsp_enter_low_power()` currently does Sleep mode only
  (`__WFI()`). Deeper modes (Stop/Standby) need a per-project wake source.
