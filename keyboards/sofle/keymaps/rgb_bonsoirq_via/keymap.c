
 /* Copyright 2021 Dane Evans
  *
  * This program is free software: you can redistribute it and/or modify
  * it under the terms of the GNU General Public License as published by
  * the Free Software Foundation, either version 2 of the License, or
  * (at your option) any later version.
  *
  * This program is distributed in the hope that it will be useful,
  * but WITHOUT ANY WARRANTY; without even the implied warranty of
  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  * GNU General Public License for more details.
  *
  * You should have received a copy of the GNU General Public License
  * along with this program.  If not, see <http://www.gnu.org/licenses/>.
  */
  // SOFLE RGB
#include QMK_KEYBOARD_H

#define INDICATOR_BRIGHTNESS 30
#define IDLE_OFF_MS 120000 // OLEDs and LEDs turn off after this much idle time

#define HSV_OVERRIDE_HELP(h, s, v, Override) h, s , Override
#define HSV_OVERRIDE(hsv, v) HSV_OVERRIDE_HELP(hsv, v) // expands HSV_* names first

// Lights the indicator, underglow, outer column and thumb cluster LEDs on both halves.
// LEDs 0-34 are the left half, 35-69 the right half.
#define SET_LAYER_ID(hsv) 	\
	{0, 1, HSV_OVERRIDE_HELP(hsv, INDICATOR_BRIGHTNESS)}, \
    {35+0, 1, HSV_OVERRIDE_HELP(hsv, INDICATOR_BRIGHTNESS)}, \
		{1, 6, hsv}, \
    {35+1, 6, hsv}, \
		{7, 4, hsv}, \
	  {35+ 7, 4, hsv}, \
		{25, 2, hsv}, \
	  {35+ 25, 2, hsv}


enum sofle_layers {
    _QWERTY = 0,
    _LOWER,
    _RAISE,
    _ADJUST
};

// LOWER/RAISE use QMK's tri-layer feature (TL_LOWR/TL_UPPR): holding both activates ADJUST.
// Its default layer numbers (1/2/3, quantum/tri_layer.h) match the enum above.

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
 * QWERTY
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  ESC |   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  |  `   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | TAB  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | Bspc |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Bspc |   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------| MUTE  |    | Play  |------+------+------+------+------+------|
 * | LShift |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | LCTR | WIN  |LALT | LOWER| /Space  /       \Enter \  |RAISE | RAlt | RCTR | ADJUST |
 *            |      |      |      |      |/       /         \      \ |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
  [_QWERTY] = LAYOUT(
    KC_ESC,     KC_1,   KC_2,       KC_3,       KC_4,       KC_5,                               KC_6,       KC_7,       KC_8,       KC_9,       KC_0,       KC_GRV,
    KC_TAB,     KC_Q,   KC_W,       KC_E,       KC_R,       KC_T,                               KC_Y,       KC_U,       KC_I,       KC_O,       KC_P,       KC_BSPC,
    KC_BSPC,    KC_A,   KC_S,       KC_D,       KC_F,       KC_G,                               KC_H,       KC_J,       KC_K,       KC_L,       KC_SCLN,    KC_QUOT,
    KC_LSFT,    KC_Z,   KC_X,       KC_C,       KC_V,       KC_B,       KC_MUTE,    KC_MPLY,    KC_N,       KC_M,       KC_COMM,    KC_DOT,     KC_SLSH,    KC_RSFT,
                        KC_LCTL,    KC_LGUI,    KC_LALT,    TL_LOWR,    KC_SPC,     KC_ENT,     TL_UPPR,    KC_RALT,    KC_RCTL,    MO(_ADJUST)
),

/* LOWER
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | trans|  F1  |  F2  |  F3  |  F4  |  F5  |                    |  F6  |  F7  |  F8  |  F9  | F10  | F11  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | trans|   1  |   2  |   3  |   4  |   5  |                    |   6  |   7  |   8  |   9  |   0  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | trans|   !  |   @  |   #  |   $  |   %  |-------.    ,-------|   ^  |   &  |   *  |   (  |   )  |   |  |
 * |------+------+------+------+------+------|  MUTE |    |       |------+------+------+------+------+------|
 * | trans|  =   |  -   |  +   |   {  |   }  |-------|    |-------|   [  |   ]  |   _  |   ?  |   \  | trans|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | LCTR | WIN  |LALT | LOWER| /Space  /       \Enter \  |RAISE | RAlt | RCTR | ADJUST |
 *            |      |      |      |      |/       /         \      \ |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_LOWER] = LAYOUT(
    _______,    KC_F1,      KC_F2,      KC_F3,      KC_F4,      KC_F5,                           KC_F6,     KC_F7,      KC_F8,      KC_F9,      KC_F10,     KC_F11,
    _______,    KC_1,       KC_2,       KC_3,       KC_4,       KC_5,                            KC_6,      KC_7,       KC_8,       KC_9,       KC_0,       KC_F12,
    _______,    KC_EXLM,    KC_AT,      KC_HASH,    KC_DLR,     KC_PERC,                         KC_CIRC,   KC_AMPR,    KC_ASTR,    KC_LPRN,    KC_RPRN,    KC_PIPE,
    _______,    KC_EQL,    KC_MINS,     KC_PLUS,    KC_LCBR,    KC_RCBR, _______,     _______,   KC_LBRC,   KC_RBRC,    KC_UNDS,    KC_QUES,    KC_BSLS,    _______,
                            _______,    _______,    _______,    _______, _______,     _______,   _______,   _______,    _______,    _______
),
/* RAISE
 * ,----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ins  | Pscr | Menu |      |      |                    |      | Prev | Play | Next |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | LAlt | LCtl |LShift|      | Caps |-------.    ,-------| Left | Down |  Up  | Right| Del  |      |
 * |------+------+------+------+------+------|  MUTE  |    |       |------+------+------+------+------+------|
 * |      | Undo |  Cut | Copy | Paste|      |-------|    |-------|      | Home | PgDn | PgUp | End  |      |
 * Knobs on RAISE: left = word left/right (Ctrl+arrows), right = line up/down (arrows).
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            | LCTR | WIN  |LALT | LOWER| /Space  /       \Enter \  |RAISE | RAlt | RCTR | ADJUST |
 *            |      |      |      |      |/       /         \      \ |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_RAISE] = LAYOUT(
    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,
    XXXXXXX,    KC_INS,     KC_PSCR,    KC_APP,     XXXXXXX,    XXXXXXX,                            XXXXXXX,    KC_MPRV,    KC_MPLY,    KC_MNXT,    XXXXXXX,    XXXXXXX,
    XXXXXXX,    KC_LALT,    KC_LCTL,    KC_LSFT,    XXXXXXX,    KC_CAPS,                            KC_LEFT,    KC_DOWN,    KC_UP,      KC_RGHT,    KC_DEL,     XXXXXXX,
    XXXXXXX,    KC_UNDO,    KC_CUT,     KC_COPY,    KC_PASTE,   XXXXXXX,    _______,    _______,    KC_HOME,    KC_PGDN,    KC_PGUP,    KC_END,     XXXXXXX,    XXXXXXX,
                            _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______,    _______
),
/* ADJUST
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | Boot |      |      |      |      |      |                    |      |NumLck|      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |Reboot|EE_CLR|      |      |      |      |                    |   ^  |  P7  |  P8  |  P9  |   *  | Del  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Hue+ |      |      |      |      |-------.    ,-------|   -  |  P4  |  P5  |  P6  |   =  |   |  |
 * |------+------+------+------+------+------|RGB tog|    |RGBmod |------+------+------+------+------+------|
 * |      | Hue- |      |      |      |      |-------|    |-------|   +  |  P1  |  P2  |  P3  |   /  |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *            |      |      |      |      | /       /       \      \  |      |  P0  |  P.  |      |
 *            |      |      |      |      |/       /         \      \ |      |      |      |      |
 *            `----------------------------------'           '------''---------------------------'
 */
[_ADJUST] = LAYOUT(
    QK_BOOT,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                           XXXXXXX,    KC_NUM, XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,
    QK_REBOOT,  EE_CLR,     XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            KC_CIRC,    KC_P7,  KC_P8,      KC_P9,      KC_ASTR,    KC_DEL,
    XXXXXXX,    UG_HUEU,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            KC_MINS,    KC_P4,  KC_P5,      KC_P6,      KC_EQL,     KC_PIPE,
    XXXXXXX,    UG_HUED,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    UG_TOGG,    UG_NEXT,    KC_PLUS,    KC_P1,  KC_P2,      KC_P3,      KC_SLSH,    _______,
                            _______,    _______,    _______,    _______,    _______,    _______,    _______,    KC_P0,  KC_PDOT,    _______
),
};

#ifdef RGBLIGHT_ENABLE
// RGB layer indicators. The order of this list defines the indices used in layer_state_set_user.
// BASE: only the indicator LED, so the underglow shows the animated effect.
const rgblight_segment_t PROGMEM layer_qwerty_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_OVERRIDE(HSV_TEAL, INDICATOR_BRIGHTNESS)},
    {35+0, 1, HSV_OVERRIDE(HSV_TEAL, INDICATOR_BRIGHTNESS)}
);
const rgblight_segment_t PROGMEM layer_lower_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_BLUE)
);
const rgblight_segment_t PROGMEM layer_raise_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_MAGENTA)
);
const rgblight_segment_t PROGMEM layer_adjust_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_WHITE)
);

// Caps Lock: indicator + thumb LEDs red on both halves.
const rgblight_segment_t PROGMEM caps_lock_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, 1, HSV_OVERRIDE(HSV_RED, INDICATOR_BRIGHTNESS)},
    {35+0, 1, HSV_OVERRIDE(HSV_RED, INDICATOR_BRIGHTNESS)},
    {25, 2, HSV_RED},
    {35+25, 2, HSV_RED}
);
// NumLock off while on ADJUST: the keypad keys would send arrows/Home/End, so warn on the right thumbs.
const rgblight_segment_t PROGMEM num_lock_off_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    {35+25, 2, HSV_ORANGE}
);

// Later entries win where segments overlap, so the lock indicators come last.
const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    layer_qwerty_lights,   // 0
    layer_lower_lights,    // 1
    layer_raise_lights,    // 2
    layer_adjust_lights,   // 3
    caps_lock_lights,      // 4
    num_lock_off_lights    // 5
);

// Runs on the master; RGBLIGHT_SPLIT syncs the layer mask to the slave.
static void update_lock_lights(layer_state_t state, led_t leds) {
    rgblight_set_layer_state(4, leds.caps_lock);
    rgblight_set_layer_state(5, layer_state_cmp(state, _ADJUST) && !leds.num_lock);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, layer_state_cmp(state, _QWERTY));
    rgblight_set_layer_state(1, layer_state_cmp(state, _LOWER));
    rgblight_set_layer_state(2, layer_state_cmp(state, _RAISE));
    rgblight_set_layer_state(3, layer_state_cmp(state, _ADJUST));
    update_lock_lights(state, host_keyboard_led_state());
    return state;
}

bool led_update_user(led_t leds) {
    update_lock_lights(layer_state, leds);
    return true;
}

void keyboard_post_init_user(void) {
    // Enable the LED layers. The effect comes from EEPROM (RGBLIGHT_DEFAULT_MODE after EE_CLR).
    rgblight_layers = my_rgb_layers;
}

// Turn the LEDs off after IDLE_OFF_MS like the OLEDs; the enable state syncs to the slave.
// Only re-enables what it disabled, so UG_TOGG off stays off.
void housekeeping_task_user(void) {
    static bool idle_off;
    if (!is_keyboard_master()) return;
    bool idle = last_input_activity_elapsed() > IDLE_OFF_MS;
    if (idle && !idle_off && rgblight_is_enabled()) {
        rgblight_disable_noeeprom();
        idle_off = true;
    } else if (!idle && idle_off) {
        rgblight_enable_noeeprom();
        idle_off = false;
    }
}
#endif

#ifdef OLED_ENABLE

// "bonsoirq" as a 128x32 bitmap (DejaVu Sans Bold), SSD1306 page order: 4 pages x 128 columns,
// each byte is 8 vertical pixels, LSB on top.
static void render_logo(void) {
    static const char PROGMEM bonsoirq_logo[] = {
        0x00, 0x00, 0x00, 0x00, 0xf0, 0xf0, 0xf0, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x70, 0x70, 0x70, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x38, 0x1c, 0x0e, 0x0e, 0x0e, 0x1e, 0x3e, 0xfc,
        0xfc, 0xf8, 0xe0, 0x00, 0x00, 0xe0, 0xf8, 0xfc, 0xfc, 0x3e, 0x1e, 0x0e, 0x0e, 0x0e, 0x1e, 0x3e,
        0xfc, 0xfc, 0xf8, 0xe0, 0x00, 0x00, 0x00, 0xfe, 0xfe, 0xfe, 0xfe, 0x38, 0x1c, 0x0e, 0x0e, 0x0e,
        0x1e, 0xfe, 0xfc, 0xfc, 0xf0, 0x00, 0x00, 0x00, 0x78, 0xfc, 0xfe, 0xfe, 0xce, 0xce, 0x8e, 0x8e,
        0x8e, 0x9c, 0x1c, 0x00, 0x00, 0x00, 0x00, 0xe0, 0xf8, 0xfc, 0xfc, 0x3e, 0x1e, 0x0e, 0x0e, 0x0e,
        0x1e, 0x3e, 0xfc, 0xfc, 0xf8, 0xe0, 0x00, 0x00, 0x00, 0xfe, 0xfe, 0xfe, 0xfe, 0x00, 0x00, 0x00,
        0x00, 0xfe, 0xfe, 0xfe, 0xfe, 0x38, 0x1c, 0x0e, 0x0e, 0x0e, 0x1e, 0x00, 0x00, 0xe0, 0xf8, 0xfc,
        0xfc, 0x3e, 0x1e, 0x0e, 0x0e, 0x0e, 0x1c, 0x38, 0xfe, 0xfe, 0xfe, 0xfe, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x7f, 0x3c, 0x38, 0x70, 0x70, 0x70, 0x78, 0x7c, 0x3f,
        0x3f, 0x1f, 0x07, 0x00, 0x00, 0x07, 0x1f, 0x3f, 0x3f, 0x7c, 0x78, 0x70, 0x70, 0x70, 0x78, 0x7c,
        0x3f, 0x3f, 0x1f, 0x07, 0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x7f, 0x7f, 0x7f, 0x7f, 0x00, 0x00, 0x00, 0x38, 0x38, 0x71, 0x71, 0x71, 0x73, 0x73, 0x73,
        0x7f, 0x3f, 0x3f, 0x1e, 0x00, 0x00, 0x00, 0x07, 0x1f, 0x3f, 0x3f, 0x7c, 0x78, 0x70, 0x70, 0x70,
        0x78, 0x7c, 0x3f, 0x3f, 0x1f, 0x07, 0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x7f, 0x00, 0x00, 0x00,
        0x00, 0x7f, 0x7f, 0x7f, 0x7f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x1f, 0x3f,
        0x3f, 0x7c, 0x78, 0x70, 0x70, 0x70, 0x38, 0x3c, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0x0f, 0x0f, 0x0f, 0x00, 0x00, 0x00, 0x00
    };

    oled_write_raw_P(bonsoirq_logo, sizeof(bonsoirq_logo));
}

#include "oled_art.h"

#define OLED_SPLASH_MS 2500   // slave shows the logo after boot
#define OLED_SAVER_MS 30000   // idle time before the slave starfield

// Copy a page-ordered bitmap (w px wide, `pages` tall) into the buffer at x/page.
static void blit(const char *data, uint8_t w, uint8_t pages, uint8_t x, uint8_t page, uint8_t stride) {
    for (uint8_t p = 0; p < pages; p++) {
        for (uint8_t i = 0; i < w; i++) {
            oled_write_raw_byte(pgm_read_byte(data + p * w + i), (page + p) * stride + x + i);
        }
    }
}

// Master: 32x128 portrait, 5 chars x 16 lines.
static void render_master(void) {
    static const char *const icons[] = {icon_base, icon_lower, icon_raise, icon_adjust};
    static const char names[][6]    = {" BASE", "LOWER", "RAISE", " ADJ "};
    uint8_t layer = get_highest_layer(layer_state);
    if (layer > _ADJUST) layer = _QWERTY;
    blit(icons[layer], 32, 4, 0, 0, 32);
    oled_set_cursor(0, 4);
    oled_write(names[layer], false);

    led_t leds = host_keyboard_led_state();
    oled_set_cursor(0, 6);
    oled_write_P(PSTR(" CAP "), leds.caps_lock);
    oled_set_cursor(0, 7);
    oled_write_P(PSTR(" NUM "), leds.num_lock);

    uint8_t mods = get_mods() | get_oneshot_mods();
    oled_set_cursor(0, 9);
    oled_write_char(' ', false);
    oled_write_char('S', mods & MOD_MASK_SHIFT);
    oled_write_char(' ', false);
    oled_write_char('C', mods & MOD_MASK_CTRL);
    oled_write_char(' ', false);
    oled_set_cursor(0, 10);
    oled_write_char(' ', false);
    oled_write_char('A', mods & MOD_MASK_ALT);
    oled_write_char(' ', false);
    oled_write_char('G', mods & MOD_MASK_GUI);
    oled_write_char(' ', false);

#ifdef RGBLIGHT_ENABLE
    // RGB on/off pill + brightness bar (line 12-13)
    oled_set_cursor(0, 12);
    oled_write_P(PSTR(" RGB "), rgblight_is_enabled());
    uint8_t fill = (uint16_t)rgblight_get_val() * 26 / 255;
    for (uint8_t x = 1; x <= 30; x++) {
        for (uint8_t y = 105; y <= 110; y++) {
            bool edge = x == 1 || x == 30 || y == 105 || y == 110;
            oled_write_pixel(x, y, edge || x - 2 < fill);
        }
    }

    // Effect name + variant (line 14, e.g. "GRAD3": UG_NEXT steps through every variant) and hue (line 15, teal = 128)
    static const struct {
        uint8_t first;
        char    name[5];
    } effects[] = {
        {RGBLIGHT_MODE_TWINKLE, "TWNK"},         {RGBLIGHT_MODE_STATIC_GRADIENT, "GRAD"}, {RGBLIGHT_MODE_SNAKE, "SNAK"},
        {RGBLIGHT_MODE_RAINBOW_SWIRL, "SWRL"},   {RGBLIGHT_MODE_RAINBOW_MOOD, "MOOD"},    {RGBLIGHT_MODE_BREATHING, "BRTH"},
        {RGBLIGHT_MODE_STATIC_LIGHT, "STAT"},
    };
    uint8_t mode = rgblight_get_mode();
    uint8_t e    = 0;
    while (e < ARRAY_SIZE(effects) - 1 && mode < effects[e].first) e++;
    oled_set_cursor(0, 14);
    oled_write(effects[e].name, false);
    oled_write_char('0' + (mode - effects[e].first) % 10, false);
    oled_set_cursor(0, 15);
    oled_write_P(PSTR("H"), false);
    oled_write(get_u8_str(rgblight_get_hue(), '0'), false);
    oled_write_P(PSTR(" "), false);
#endif
}

// Slave: 128x32 landscape. Cat on the left 64 px, small logo on the right.
// No WPM tracking: the cat runs its own loop, idle 10-15 s, then "types" for 3-8 s.
// Frames from keyboards/horrortroll/handwired_k552/lib/bongocat.c.
static void render_cat(void) {
    static const char *const idle[] = {cat_idle0, cat_idle1, cat_idle2, cat_idle3, cat_idle4};
    static bool              typing = true; // flips to idle on the first call
    static uint32_t          phase_start, phase_end;
    static uint16_t          t;
    static uint8_t           n;
    if (timer_expired32(timer_read32(), phase_end)) {
        typing      = !typing;
        phase_start = timer_read32();
        phase_end   = phase_start + (typing ? 3000 + rand() % 5000 : 10000 + rand() % 5000);
    }
    if (timer_elapsed(t) > (typing ? 120 : 300)) {
        t = timer_read();
        n++;
    }
    const char *frame = !typing                                ? idle[n % 5]
                        : timer_elapsed32(phase_start) < 400 ? cat_prep // paws up before tapping
                        : n % 2                                ? cat_tap1
                                                               : cat_tap0;
    blit(frame, 64, 4, 0, 0, OLED_DISPLAY_WIDTH);
}

#define STAR_COUNT 24
static struct {
    uint8_t x, y, speed;
} stars[STAR_COUNT];

static void render_starfield(bool init) {
    for (uint8_t i = 0; i < STAR_COUNT; i++) {
        if (init) {
            stars[i].x     = rand() % OLED_DISPLAY_WIDTH;
            stars[i].y     = rand() % OLED_DISPLAY_HEIGHT;
            stars[i].speed = 1 + rand() % 3;
        }
        oled_write_pixel(stars[i].x, stars[i].y, false);
        if (stars[i].x < stars[i].speed) {
            stars[i].x = OLED_DISPLAY_WIDTH - 1;
            stars[i].y = rand() % OLED_DISPLAY_HEIGHT;
        } else {
            stars[i].x -= stars[i].speed;
        }
        oled_write_pixel(stars[i].x, stars[i].y, true);
    }
}

static void render_slave(void) {
    enum { SPLASH, MAIN, SAVER };
    static uint8_t view = SPLASH;
    uint8_t        next = timer_read32() < OLED_SPLASH_MS ? SPLASH : last_input_activity_elapsed() > OLED_SAVER_MS ? SAVER : MAIN;
    bool           init = next != view;
    if (init) {
        oled_clear();
        view = next;
    }
    switch (view) {
        case SPLASH:
            render_logo();
            break;
        case MAIN:
            render_cat();
            blit(logo_small, 64, 4, 64, 0, OLED_DISPLAY_WIDTH);
            break;
        case SAVER:
            render_starfield(init);
            break;
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (is_keyboard_master()) {
        return OLED_ROTATION_270;
    }
    return rotation;
}

bool oled_task_user(void) {
    // Own timeout instead of OLED_TIMEOUT: the slave only sees its own key presses,
    // but SPLIT_ACTIVITY_ENABLE syncs the master's activity time to it.
    if (last_input_activity_elapsed() > IDLE_OFF_MS) {
        oled_off();
        return false;
    }
    oled_on();
    if (is_keyboard_master()) {
        render_master();
    } else {
        render_slave();
    }
    return false;
}

#endif

#ifdef ENCODER_ENABLE

    #if defined(ENCODER_MAP_ENABLE)
    const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
        [_QWERTY] =     { ENCODER_CCW_CW(KC_VOLD, KC_VOLU),  ENCODER_CCW_CW(MS_WHLD, MS_WHLU)  },
        [_LOWER] =      { ENCODER_CCW_CW(KC_VOLD, KC_VOLU),  ENCODER_CCW_CW(MS_WHLD, MS_WHLU)  },
        [_RAISE] =      { ENCODER_CCW_CW(C(KC_LEFT), C(KC_RGHT)),  ENCODER_CCW_CW(KC_DOWN, KC_UP)  },
        [_ADJUST] =     { ENCODER_CCW_CW(UG_VALD, UG_VALU),  ENCODER_CCW_CW(UG_SATD, UG_SATU)  },
    };
    #endif

#endif
