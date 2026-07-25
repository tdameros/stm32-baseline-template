# stm32-baseline-template

Template STM32 pour projets à forte contrainte (spatial) : low power, faible
empreinte flash/RAM. Bare-metal, CMake + arm-none-eabi-gcc.

## Principe

- **CubeMX reste la source de vérité.** Chaque board sous `boards/<nom>/`
  est exactement ce que génère STM32CubeMX/CubeIDE (Inc/, Src/, Drivers/,
  startup, linker, CMakeLists.txt, .ioc). On ne touche jamais à ces fichiers
  en dehors des marqueurs `USER CODE BEGIN/END`, pour que la régénération
  reste sans risque.
- **Le code applicatif est partagé et portable**, hors de tout dossier
  CubeMX : `src/app`, `src/power`, `inc/bsp.h`. Il ne dépend d'aucun header
  vendor (HAL/CMSIS) — seulement de `bsp.h`.
- **Chaque board implémente `bsp.h`** dans un fichier hand-written à côté du
  code généré (ex: `boards/nucleo_f401re/bsp_nucleo_f401re.c`), jamais dans
  `Inc/`/`Src/` pour ne pas entrer en collision avec une régénération.

```
inc/bsp.h              interface générique implémentée par chaque board
src/app/                logique applicative portable (app_init/app_run)
src/power/               politique low-power portable
boards/<nom>/            un board = un export CubeMX intact
  Inc/, Src/, Drivers/    généré par CubeMX, ne pas éditer hors USER CODE
  startup_*.s, *.ld       généré par CubeMX
  CMakeLists.txt          généré par CubeMX ; sections "Add user..." pointent
                          vers src/app, src/power, inc/ et le bsp adapter
  bsp_<nom>.c/.h          hand-written, implémente inc/bsp.h pour ce board
```

## Ajouter un nouveau board

1. Dans STM32CubeMX, configurer le MCU/la carte cible, générer un projet
   CMake, copier tout le contenu généré dans `boards/<nom>/`.
2. Créer `boards/<nom>/bsp_<nom>.c/.h` qui implémente les fonctions de
   `inc/bsp.h` (`bsp_enter_low_power`, `bsp_get_tick_ms`, ...) avec la HAL de
   ce board.
3. Dans `boards/<nom>/CMakeLists.txt`, section *Add sources to executable* /
   *Add include paths* (déjà prévues par CubeMX pour l'usage), ajouter :
   ```cmake
   target_sources(${CMAKE_PROJECT_NAME} PRIVATE
       bsp_<nom>.c
       ${CMAKE_CURRENT_SOURCE_DIR}/../../src/app/app.c
       ${CMAKE_CURRENT_SOURCE_DIR}/../../src/power/low_power.c
   )
   target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
       ${CMAKE_CURRENT_SOURCE_DIR}/../../inc
       ${CMAKE_CURRENT_SOURCE_DIR}/../../src/app
       ${CMAKE_CURRENT_SOURCE_DIR}/../../src/power
   )
   ```
4. Dans `boards/<nom>/Src/main.c`, uniquement dans les marqueurs USER CODE :
   - `USER CODE BEGIN Includes` : `#include "app.h"`
   - `USER CODE BEGIN 2` : `app_init();`
   - `USER CODE BEGIN WHILE` : `app_run();` (avant le `USER CODE END WHILE`)

Ces quatre marqueurs sont préservés par CubeMX à chaque régénération : le
branchement app/bsp survit à un re-génère.

## Build

```sh
make build                              # BOARD=nucleo_f401re CONFIG=Debug
make BOARD=nucleo_f401re CONFIG=Release build
make size                               # empreinte flash/RAM (arm-none-eabi-size)
make flash                              # objcopy + st-flash (STM32F401xx_FLASH.ld @ 0x08000000)
make clean
```

Le Makefile ne fait qu'appeler `cmake --preset <CONFIG>` dans
`boards/$(BOARD)/` — les presets/toolchain restent ceux générés par CubeIDE,
inchangés.

## Low power : où on en est

`bsp_enter_low_power()` (implémenté dans chaque board) fait aujourd'hui un
simple `__WFI()` — **Sleep mode** : le cœur est gelé, SysTick et les
périphériques continuent de tourner, réveil immédiat au prochain tick (1 ms)
ou IRQ. Ça marche out-of-the-box, sans aucune config CubeMX supplémentaire.

Pour aller plus loin (Stop mode via `HAL_PWR_EnterSTOPMode`, Standby), il
faut configurer une source de réveil dans CubeMX (RTC wakeup timer, LPTIM,
EXTI) — spécifique à chaque projet/board, donc volontairement pas encore
implémenté ici. Sans source de réveil configurée, un appel Stop mode ne se
réveille jamais.

## Empreinte actuelle (nucleo_f401re, Debug, -O0)

```
RAM:   1584 B / 96 KB   (1.6%)
FLASH: 4912 B / 512 KB  (0.9%)
```
