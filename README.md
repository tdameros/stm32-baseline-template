# stm32-baseline-template

STM32 template for constrained projects: low power, small
flash/RAM footprint. Bare-metal, CMake + arm-none-eabi-gcc.

## Structure

- `boards/<name>/` — one board = one untouched STM32CubeMX export. Never
  edit these files outside `USER CODE BEGIN/END` markers, so regenerating
  from CubeMX stays safe.
- `boards/<name>/bsp_<name>.c/.h` — hand-written adapter implementing
  `inc/bsp.h` for that board.
- `src/` — portable application code (`app`, `power`, `uart`, `log`, `shell`).
  No vendor HAL dependency, only `bsp.h`.
- `lib/` — vendored third-party libraries (lwrb, lwprintf, microrl, microsh,
  sha256), pinned versions.
- `tools/mkpasswd.c` — host-side tool to generate shell login credentials.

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
- Shell: `src/shell` is an interactive console (login + `passwd`) over the
  same UART as the log. Ships with demo accounts (debug/admin, password
  "demo") — replace them with `tools/mkpasswd.c` before real use, and swap
  `lib/sha256` (example-grade, unaudited) for a vetted hash implementation.
  Set `MICROSH_CFG_CONSOLE_SESSIONS` to `0` in `inc/microsh_user_config.h`
  for a plain debug shell with no login (drops the demo credentials and
  sha256 from the build too). Add commands in `src/shell/shell_commands.c`
  (comes with `help`, `version`, `echo` as examples).
