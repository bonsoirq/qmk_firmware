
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

#define HSV_OVERRIDE_HELP(h, s, v, Override) h, s , Override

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
const rgblight_segment_t PROGMEM layer_qwerty_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_GOLDENROD)
);
const rgblight_segment_t PROGMEM layer_lower_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_TEAL)
);
const rgblight_segment_t PROGMEM layer_raise_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_BLUE)
);
const rgblight_segment_t PROGMEM layer_adjust_lights[] = RGBLIGHT_LAYER_SEGMENTS(
    SET_LAYER_ID(HSV_PURPLE)
);

const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    layer_qwerty_lights,   // 0
    layer_lower_lights,    // 1
    layer_raise_lights,    // 2
    layer_adjust_lights    // 3
);

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, layer_state_cmp(state, _QWERTY));
    rgblight_set_layer_state(1, layer_state_cmp(state, _LOWER));
    rgblight_set_layer_state(2, layer_state_cmp(state, _RAISE));
    rgblight_set_layer_state(3, layer_state_cmp(state, _ADJUST));
    return state;
}

void keyboard_post_init_user(void) {
    // Enable the LED layers
    rgblight_layers = my_rgb_layers;

    rgblight_mode(10); // haven't found a way to set this in a more useful way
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

static void print_status_narrow(void) {
    oled_write_P(PSTR("\n\n"), false);
    oled_write_ln_P(PSTR("Sofle\nRGB"), false);

    oled_write_ln_P(PSTR(""), false);
    oled_write_ln_P(PSTR("Qwrt"), false);
    oled_write_P(PSTR("\n\n"), false);

    // Print current layer
    oled_write_ln_P(PSTR("LAYER"), false);
    switch (get_highest_layer(layer_state)) {
        case _QWERTY:
            oled_write_P(PSTR("Base\n"), false);
            break;
        case _RAISE:
            oled_write_P(PSTR("Raise"), false);
            break;
        case _LOWER:
            oled_write_P(PSTR("Lower"), false);
            break;
        case _ADJUST:
            oled_write_P(PSTR("Adj\n"), false);
            break;
        default:
            oled_write_ln_P(PSTR("Undef"), false);
    }
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (is_keyboard_master()) {
        return OLED_ROTATION_270;
    }
    return rotation;
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        print_status_narrow();
    } else {
        render_logo();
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
