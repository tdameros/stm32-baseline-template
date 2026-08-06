# stm32-baseline-template

STM32 template for constrained projects: low power, small
flash/RAM footprint. Bare-metal, CMake + arm-none-eabi-gcc.

## Structure

- `boards/<name>/` — one board = one untouched STM32CubeMX export. Never
  edit these files outside `USER CODE BEGIN/END` markers, so regenerating
  from CubeMX stays safe. `boards/linux_host` is the one exception: no MCU,
  no CubeMX, just a bsp implementation over POSIX for dev/test without
  hardware (`make BOARD=linux_host build`).
- `boards/<name>/bsp_<name>.c` (+ `.h` only if that board needs to expose
  something beyond the generic contract) — hand-written adapter implementing
  `inc/bsp.h` for that board.
- `src/` — portable application code (`app`, `power`, `uart`, `log`, `shell`,
  `button`, `drivers`, `network`). No vendor HAL dependency, only `bsp.h`.
- `lib/` — vendored third-party libraries (lwrb, lwprintf, microrl, microsh,
  sha256), pinned versions. `lib/log` is the one exception: first-party, no
  transport dependency, meant to be copied as-is into other projects.
- `tools/mkpasswd.c` — host-side tool to generate shell login credentials.
- `tests/` — native unit tests (utest.h, `lib/utest`) for portable `src/`
  modules. Built and run with the host compiler, not a board's toolchain;
  modules that touch `bsp.h` get a minimal test-only stub instead of a real
  board (see `tests/bsp_stub.c`).

## Build

```sh
make build                              # BOARD=nucleo_f401re CONFIG=Debug
make BOARD=nucleo_f401re CONFIG=Release build
make size
make flash
make clean
```

## Tests

```sh
cmake -S tests -B tests/build
cmake --build tests/build
./tests/build/tests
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

- Logging: `log_printf()` (`src/log`) is non-blocking, backed by a
  ring-buffer UART driver (`src/uart`) and lwprintf -- this part is
  project-specific, since it depends on the actual transport.
  `LOG_ERROR/WARN/INFO/DEBUG(...)` come from `lib/log/include/log_levels.h`
  instead: a level gated at compile time by `LOG_LEVEL` (set per
  board/config in `boards/<name>/CMakeLists.txt`) calling a sink named
  `log_printf` by default (override via `LOG_SINK`). Below the configured
  level, a call compiles to nothing, including its format string, so
  disabled levels cost zero flash. Defaults to `LOG_LEVEL_INFO` if unset.
  `lib/log` has no dependency on `src/log` or any transport, so it's meant
  to be copied as-is into other projects; only the sink is project-specific.
- Low power: `bsp_enter_low_power()` currently does Sleep mode only
  (`__WFI()`). Deeper modes (Stop/Standby) need a per-project wake source.
- Shell: `src/shell` is an interactive console (password + `passwd`) over the
  same UART as the log. Single account, password-only prompt (no username to
  type) — ships with demo password "demo", replace it with `tools/mkpasswd.c`
  before real use, and swap `lib/sha256` (example-grade, unaudited) for a
  vetted hash implementation.
  Set `MICROSH_CFG_CONSOLE_SESSIONS` to `0` in `inc/microsh_user_config.h`
  for a plain debug shell with no login (drops the demo credentials and
  sha256 from the build too). Add commands in `src/shell/shell_commands.c`
  (comes with `help`, `version`, `echo` as examples).
- Peripherals: `inc/bsp.h` also covers a status LED, a user button (EXTI,
  debounced in `src/button`) and an I2C bus (register/memory-addressed
  reads and writes, the pattern most sensors and EEPROMs use). For
  nucleo_f401re this needs enabling in CubeMX first: label PA5 "LD2", set
  PC13 as GPIO_EXTI13 with a pull-up and falling-edge trigger labeled "B1"
  (enable NVIC.EXTI15_10_IRQn), and enable the I2C1 peripheral. `src/drivers`
  has a working generic EEPROM driver and a temperature sensor skeleton
  (register maps are chip-specific, so that one needs its datasheet filled in).
- Ethernet/TCP: `inc/bsp.h` has a frame-level contract
  (`bsp_ethernet_init/link_is_up/get_mac_address/transmit_frame`), and
  `src/network` is the (unwired) skeleton that will bridge it to lwIP once a
  board with an Ethernet MAC exists and lwIP is vendored into `lib/lwip`
  (same pinning discipline as the other libs). `src/network/tcp_server.c` is
  where the actual server logic goes, against lwIP's raw/callback API.
- CI (`.github/workflows/ci.yml`): on every push/PR to `main` --
  `clang-format` check (`.clang-format`, first-party files only), builds
  `nucleo_f401re` (Debug+Release) and `linux_host`, and runs `tests/`.
