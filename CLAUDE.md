# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repo is

A personal fork of QMK firmware (`origin` = bonsoirq/qmk_firmware, `upstream` = qmk/qmk_firmware) used only to build firmware for one DIY **Sofle RGB** split keyboard. The only code that matters is the custom keymap:

```
keyboards/sofle/keymaps/rgb_bonsoirq_via/   # keymap.c, config.h, rules.mk
```

Work happens on branch `rgb-via`. The fork's `master` was last synced with upstream in Aug 2024. Everything else in the tree is stock QMK: change it only when there is no other way. Don't merge or rebase onto upstream unless the user asks. Upstream QMK has changed a lot since then (keycode renames, keymaps moved to `qmk_userspace`), so expect breakage.

## Working with the user (hardware in the loop)

Flashing and testing need someone to physically handle the keyboard. Whenever a step needs that (plugging or unplugging a half, entering the bootloader, copying a `.uf2`, pressing keys, checking LEDs/OLED/encoders), **tell the user exactly what to do, then stop and wait for them to confirm** before you continue. Never assume a flash worked or a key behaves a certain way.

## Hardware facts

- Controllers: **RP2040 Pro Micro-compatible boards**, confirmed on both halves (Dec 2026): its bootloader enumerates as `2e8a:0003` "RP2 Boot" with an `RPI-RP2` drive. Always build with QMK's converter (`CONVERT_TO=promicro_rp2040`). The old AVR `.hex` in the repo root comes from an earlier ATmega32U4 setup and isn't used.
- `MASTER_LEFT` is set in `config.h`: the USB cable must go into the **left** half. Both halves run the same firmware image, but each half must be flashed separately.
- RGB uses **RGBLIGHT** (not RGB Matrix): 70 WS2812 LEDs, `RGBLED_SPLIT {35, 35}`, data pin `D3` (the converter remaps it). LED indices `0–34` are the left half and `35–69` the right half. That's why the segment macros in `keymap.c` add `35+` for the right half.
- 2 encoders (left: volume, right: mouse wheel; RGB val/sat on ADJUST), configured with `ENCODER_MAP_ENABLE`. `ENCODER_DIRECTION_FLIP` is set.
- OLED: the master shows layer status (rotated 270°). The slave shows a "bonsoirq" 128×32 raw bitmap (`render_logo`, `oled_write_raw_P`), not rotated, in SSD1306 page order. To regenerate it, run `/usr/bin/python3 -I keyboards/sofle/keymaps/rgb_bonsoirq_via/gen_logo.py <text> <font.ttf> <out.c> <preview.png>`. It needs PIL, which only the system Python has, not mise's. Paste `out.c` into the `bonsoirq_logo[]` array and check `preview.png` first.
- The pin and matrix definitions live in `keyboards/sofle/rev1/keyboard.json` (data-driven). `keyboards/sofle/info.json` holds the shared features.

## Build & flash

The `qmk` CLI comes from the CachyOS/Arch `extra` repo (`pacman -S qmk`, which pulls in the toolchains and udev rules). This QMK snapshot also needs `python-appdirs`, which the newer `qmk` package no longer installs. `user.qmk_home` points at this checkout. The system compilers (gcc 16) are much newer than this 2024 QMK snapshot, so watch for new warnings that are treated as errors.

```bash
# RP2040 controllers (current setup)
qmk compile -kb sofle/rev1 -km rgb_bonsoirq_via -e CONVERT_TO=promicro_rp2040
#   -> sofle_rev1_rgb_bonsoirq_via_promicro_rp2040.uf2 in the repo root

# AVR Pro Micro (legacy)
qmk compile -kb sofle/rev1 -km rgb_bonsoirq_via
#   -> sofle_rev1_rgb_bonsoirq_via.hex

# Make equivalent / Docker
make sofle/rev1:rgb_bonsoirq_via CONVERT_TO=promicro_rp2040
util/docker_build.sh sofle/rev1:rgb_bonsoirq_via   # pass the CONVERT_TO env through if needed

qmk lint -kb sofle/rev1 -km rgb_bonsoirq_via        # sanity check of keymap/config
qmk clean                                           # wipe .build/
```

Flashing RP2040: put the half into its bootloader. A **double tap** of the PCB reset button works (the converter's QMK_PM2040 board enables double-tap reset with a 500 ms window); a single tap just reboots. On the left half, `QK_BOOT` also works: hold ADJUST (right thumb) and press the top-left key. The half then appears as the `RPI-RP2` drive (`2e8a:0003`). **This machine doesn't automount it, and Claude can't mount it** (polkit needs an interactive agent). Ask the user to mount it (`udisksctl mount -b /dev/disk/by-label/RPI-RP2` or via the file manager), then copy the `.uf2` to `/run/media/$USER/RPI-RP2/` and `sync`. `qmk flash` relies on the same mount, so it hangs without one. Repeat for the other half. Never plug or unplug the TRRS cable while USB is connected. After changing split, EEPROM, or RGB layout settings, it can help to clear EEPROM (`EE_CLR` on ADJUST).

Build outputs land in the repo root (`*.hex`, `*.uf2`, `*.bin`) and in `.build/`. There are no tests to run for the keymap: compile success plus the user checking on the real hardware is the verification loop.

## Keymap architecture (`keymap.c`)

- Layers enum: `_QWERTY (0)`, `_LOWER`, `_RAISE`, `_ADJUST` (Colemak-DH was removed in Dec 2026). The thumb keys use QMK's tri-layer feature: `TL_LOWR`/`TL_UPPR`, and holding both gives ADJUST. `MO(_ADJUST)` on the right outer thumb gives ADJUST directly. The default tri-layer numbers (1/2/3 in `quantum/tri_layer.h`) match the enum, so reordering layers needs `TRI_LAYER_*_LAYER` defines. There are no custom keycodes and no `process_record_user`.
- The **RGB layer indicators** use `rgblight_layers`. `my_rgb_layers[]` (RGBLIGHT_LAYERS_LIST) is indexed by position, and `layer_state_set_user` turns those indices on and off. The index order in the list must match the indices used in `layer_state_set_user`. Right now they follow the enum order (0–3). Keep both in sync when you add or reorder layers.
- The `SET_*` macros build RGBLIGHT segments from LED index ranges, for example `SET_LAYER_ID` lights the indicator, underglow, outer column and thumb LEDs on both halves.
- `encoder_map` needs one entry per layer. Keep it in sync with the layers enum.
- `keyboard_post_init_user` forces `rgblight_mode(10)` at boot.
- The ASCII-art comments above each layer are hand-maintained and can drift from the actual `LAYOUT(...)`. Trust the code.
- `layers.html` is a visual map of the layers, generated from `keymap.c` and `keyboard.json`. Regenerate it after every keymap change:
  `python3 -I keyboards/sofle/keymaps/rgb_bonsoirq_via/gen_layers.py keyboards/sofle/keymaps/rgb_bonsoirq_via/keymap.c keyboards/sofle/rev1/keyboard.json keyboards/sofle/keymaps/rgb_bonsoirq_via/layers.html`
  The script expects layers named `_QWERTY/_LOWER/_RAISE/_ADJUST` (see `LAYER_INFO`) and needs a `LABELS` entry for any new keycode you want shown nicely.

## Config gotchas (`config.h` / `rules.mk`)

- **VIA is enabled** (`VIA_ENABLE = yes`, the default of 4 dynamic layers matches the keymap). The active keymap is stored on the keyboard, and VIA edits take priority over `keymap.c`. After you change `keymap.c` and flash, the user must clear the keyboard's memory (`EE_CLR` on ADJUST: second row, second key) to see the change. That also resets the RGB settings. VIA only resets its stored keymap by itself when the **build date** (YY-MM-DD, `quantum/via.c`) changes, so flashing twice on the same day keeps the old stored keymap. If the stored keymap makes ADJUST unreachable, use **Bootmagic** instead: hold Esc (top-left, left half) while plugging USB into the left half. That clears EEPROM and enters the bootloader; then just replug.
- `config.h` was adapted from the stock `rgb_default` keymap. The dead RGB Matrix blocks were removed. Only `RGBLIGHT_EFFECT_RAINBOW_MOOD` is enabled, so `rgblight_mode(10)` in `keyboard_post_init_user` may not select what its number suggests.
- The USB manufacturer string is overridden to "bonsoirq" in the keymap `config.h` (with `#undef`, because the generated `info_config.h` from `keyboard.json` is included first). VID/PID stay `fc32:0287` so VIA still recognises the keyboard.
- Use the keycode names of this QMK snapshot (for example `MS_WHLU`, `RGB_HUI`, `QK_BOOT`). If a newer name doesn't compile, check `quantum/keycodes.h`.
