# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repo is

A personal fork of QMK firmware (`origin` = bonsoirq/qmk_firmware, `upstream` = qmk/qmk_firmware) used only to build firmware for one DIY **Sofle RGB** split keyboard. The only code that matters is the custom keymap:

```
keyboards/sofle/keymaps/rgb_bonsoirq_via/   # keymap.c, config.h, rules.mk
```

Work happens on branch `rgb-via`, rebased onto upstream `master` on 2026-12-18. Everything else in the tree is stock QMK: change it only when there is no other way. Only rebase onto upstream again when the user asks. Afterwards run `make git-submodule`, recompile, and check for renamed or removed keycodes.

## Working with the user (hardware in the loop)

Flashing and testing need someone to physically handle the keyboard. Whenever a step needs that (plugging or unplugging a half, entering the bootloader, copying a `.uf2`, pressing keys, checking LEDs/OLED/encoders), **tell the user exactly what to do, then stop and wait for them to confirm** before you continue. Never assume a flash worked or a key behaves a certain way.

## Hardware facts

- Controllers: **RP2040 Pro Micro-compatible boards**, confirmed on both halves (Dec 2026): its bootloader enumerates as `2e8a:0003` "RP2 Boot" with an `RPI-RP2` drive. The keymap's `rules.mk` sets `CONVERT_TO = sparkfun_pm2040`, so no `-e` flag is needed. Upstream deprecated `promicro_rp2040`, which was only an alias for it. The old AVR `.hex` in the repo root comes from an earlier ATmega32U4 setup and isn't used.
- `MASTER_LEFT` is set in `config.h`: the USB cable must go into the **left** half. Both halves run the same firmware image, but each half must be flashed separately.
- RGB uses **RGBLIGHT** (not RGB Matrix): 70 WS2812 LEDs, `RGBLED_SPLIT {35, 35}`, data pin `D3` (the converter remaps it). LED indices `0–34` are the left half and `35–69` the right half. That's why the segment macros in `keymap.c` add `35+` for the right half.
- 2 encoders (left: volume, right: mouse wheel; RGB val/sat on ADJUST), configured with `ENCODER_MAP_ENABLE`. `ENCODER_DIRECTION_FLIP` is set.
- OLED (all in `keymap.c`, art in `oled_art.h`): the master (rotated 270°, 32×128) shows a 32×32 layer icon + name, CAP/NUM lock and S/C/A/G mod pills (inverted when active), RGB on/off + a brightness bar, and the rgblight effect + variant (e.g. `GRAD3`) and hue (`H128` = teal) on the bottom two lines. `UG_NEXT` steps through every variant (36 steps in total), and static gradient/swirl/twinkle spread hues across all 70 LEDs, so the halves differ there by design. The slave (128×32, not rotated) shows the "bonsoirq" logo (`render_logo`) as a 2.5 s boot splash, then a bongo cat (left 64 px; frames from QMK's in-tree `keyboards/horrortroll/handwired_k552/lib/bongocat.c`, GPL-2.0-or-later, cropped from 128×32 to x 22..85) next to a small "bonsoirq" (`logo_small`), then a starfield screensaver after 30 s idle. There's no WPM tracking (removed because the keyboard felt laggy): the cat loops on its own, idle 10–15 s, then "types" 3–8 s. Both screens and the LEDs turn off after `IDLE_OFF_MS` (2 min idle), done in `oled_task_user` with `OLED_TIMEOUT 0`, because the slave only sees its own key presses; `SPLIT_ACTIVITY_ENABLE` (config.h) gives it the master's activity time. OLED I2C runs at 400 kHz (`I2C1_CLOCK_SPEED`, default 100 kHz): `oled_render` sends one dirty block per main-loop pass and blocks while it does, so animations cost scan time. Bitmaps are SSD1306 page order and are copied with `blit()`.
- Regenerating art needs PIL, which only the system Python has, not mise's. Icons + cat frames: `/usr/bin/python3 -I keyboards/sofle/keymaps/rgb_bonsoirq_via/gen_oled_art.py /usr/share/fonts/TTF/DejaVuSans-Bold.ttf keyboards/horrortroll/handwired_k552/lib/bongocat.c keyboards/sofle/keymaps/rgb_bonsoirq_via/oled_art.h <preview.png>` writes the header directly. Logo: `/usr/bin/python3 -I keyboards/sofle/keymaps/rgb_bonsoirq_via/gen_logo.py <text> <font.ttf> <out.c> <preview.png>`, then paste `out.c` into `bonsoirq_logo[]`. Check the previews first.
- `qmk lint` reports missing license headers on `config.h`/`keymap.c`; this is known and harmless.
- The pin and matrix definitions live in `keyboards/sofle/rev1/keyboard.json` (data-driven). `keyboards/sofle/info.json` holds the shared features.

## Build & flash

The `qmk` CLI comes from the CachyOS/Arch `extra` repo (`pacman -S qmk`, which pulls in the toolchains and udev rules). `user.qmk_home` points at this checkout.

```bash
qmk compile -kb sofle/rev1 -km rgb_bonsoirq_via
#   -> sofle_rev1_rgb_bonsoirq_via.uf2 in the repo root (converter comes from rules.mk)

qmk lint -kb sofle/rev1 -km rgb_bonsoirq_via        # sanity check of keymap/config
qmk clean                                           # wipe .build/
```

Flashing RP2040: put the half into its bootloader. A **double tap** of the PCB reset button works (the converter's QMK_PM2040 board enables double-tap reset with a 500 ms window); a single tap just reboots. On the left half, `QK_BOOT` also works: hold ADJUST (right thumb) and press the top-left key. The half then appears as the `RPI-RP2` drive (`2e8a:0003`). **This machine doesn't automount it, and Claude can't mount it** (polkit needs an interactive agent). Ask the user to mount it (`udisksctl mount -b /dev/disk/by-label/RPI-RP2` or via the file manager), then copy the `.uf2` to `/run/media/$USER/RPI-RP2/` and `sync`. `qmk flash` relies on the same mount, so it hangs without one. Repeat for the other half. Never plug or unplug the TRRS cable while USB is connected. After changing split, EEPROM, or RGB layout settings, it can help to clear EEPROM (`EE_CLR` on ADJUST).

Build outputs land in the repo root (`*.hex`, `*.uf2`, `*.bin`) and in `.build/`. There are no tests to run for the keymap: compile success plus the user checking on the real hardware is the verification loop.

## Keymap architecture (`keymap.c`)

- Layers enum: `_QWERTY (0)`, `_LOWER`, `_RAISE`, `_ADJUST` (Colemak-DH was removed in Dec 2026). The thumb keys use QMK's tri-layer feature: `TL_LOWR`/`TL_UPPR`, and holding both gives ADJUST. `MO(_ADJUST)` on the right outer thumb gives ADJUST directly. The default tri-layer numbers (1/2/3 in `quantum/tri_layer.h`) match the enum, so reordering layers needs `TRI_LAYER_*_LAYER` defines. There are no custom keycodes and no `process_record_user`.
- The **RGB layer indicators** use `rgblight_layers`. `my_rgb_layers[]` (RGBLIGHT_LAYERS_LIST) is indexed by position, and `layer_state_set_user` turns those indices on and off. The index order in the list must match the indices used in `layer_state_set_user`. Right now 0–3 follow the enum order, then 4 = Caps Lock (indicator + thumbs red, both halves) and 5 = NumLock-off warning (right thumbs orange, only while on ADJUST), both set by `update_lock_lights` from `layer_state_set_user` and `led_update_user`. Later entries win where segments overlap, so keep the lock layers last. Keep the list and the indices in sync when you add or reorder layers. Everything runs on the master; `RGBLIGHT_SPLIT` (implied by `RGBLED_SPLIT`) syncs the layer mask and on/off state to the slave, so no `SPLIT_LED_STATE_ENABLE` is needed.
- The `SET_*` macros build RGBLIGHT segments from LED index ranges, for example `SET_LAYER_ID` lights the indicator, underglow, outer column and thumb LEDs on both halves (used by LOWER/RAISE/ADJUST). Layer colours: BASE teal (indicator LED only, so the underglow shows the effect; pick a hue-based effect and set the hue to teal for a teal-tinted underglow), LOWER blue, RAISE magenta, ADJUST white. Red/orange are reserved for the lock indicators. Pass `HSV_*` names to `HSV_OVERRIDE(hsv, v)`, not `HSV_OVERRIDE_HELP`, which only works through another macro level.
- The ADJUST numpad uses keypad keycodes (`KC_P0`–`KC_P9`, kept on purpose). With the computer's NumLock off they act as arrows/Home/End/PgUp/PgDn, which looks like RAISE leaking through. Fix: `KC_NUM` on ADJUST.
- `encoder_map` needs one entry per layer. Keep it in sync with the layers enum.
- The effect isn't forced at boot: the mode lives in EEPROM, `UG_NEXT` cycles and saves it, and `EE_CLR` resets it to `RGBLIGHT_DEFAULT_MODE` (rainbow mood). `housekeeping_task_user` turns the LEDs off after `IDLE_OFF_MS` (2 min, shared with the OLEDs) and only re-enables them if it was the one that turned them off.
- The ASCII-art comments above each layer are hand-maintained and can drift from the actual `LAYOUT(...)`. Trust the code.
- `layers.html` is a visual map of the layers, generated from `keymap.c` and `keyboard.json`. Regenerate it after every keymap change:
  `python3 -I keyboards/sofle/keymaps/rgb_bonsoirq_via/gen_layers.py keyboards/sofle/keymaps/rgb_bonsoirq_via/keymap.c keyboards/sofle/rev1/keyboard.json keyboards/sofle/keymaps/rgb_bonsoirq_via/layers.html`
  The script expects layers named `_QWERTY/_LOWER/_RAISE/_ADJUST` (see `LAYER_INFO`) and needs a `LABELS` entry for any new keycode you want shown nicely.

## Config gotchas (`config.h` / `rules.mk`)

- **VIA is enabled** (`VIA_ENABLE = yes`, the default of 4 dynamic layers matches the keymap). The active keymap is stored on the keyboard, and VIA edits take priority over `keymap.c`. After you change `keymap.c` and flash, the user must clear the keyboard's memory (`EE_CLR` on ADJUST: second row, second key) to see the change. That also resets the RGB settings. VIA only resets its stored keymap by itself when the **build date** (YY-MM-DD, `quantum/via.c`) changes, so flashing twice on the same day keeps the old stored keymap. If the stored keymap makes ADJUST unreachable, use **Bootmagic** instead: hold Esc (top-left, left half) while plugging USB into the left half. That clears EEPROM and enters the bootloader; then just replug.
- `config.h` was adapted from the stock `rgb_default` keymap. The dead RGB Matrix blocks were removed. Enabled effects: breathing, rainbow mood, rainbow swirl, snake, static gradient, twinkle. Mode numbers depend on which effects are compiled in, so always use the `RGBLIGHT_MODE_*` names, and expect a stored mode to change meaning when the effect list changes.
- The USB manufacturer string is overridden to "bonsoirq" in the keymap `config.h` (with `#undef`, because the generated `info_config.h` from `keyboard.json` is included first). VID/PID stay `fc32:0287` so VIA still recognises the keyboard.
- Underglow keycodes are `UG_*` (`UG_HUEU`, `UG_TOGG`, `UG_NEXT`, …): upstream removed the old `RGB_*` names. Mouse keys are `MS_*`. When a name doesn't compile, check `quantum/keycodes.h`.
