#include QMK_KEYBOARD_H

enum layer_number {
  _BASE = 0,
  _LAYER1,
  _LAYER2,
  _SHIFT,   // MO(1) + MO(2) held together: base letters with Shift
  _FN,      // LAlt + Bksp held together: F keys, HEB_FW, HEB_SYNC
};

enum custom_keycodes {
  HEB_FW = SAFE_RANGE,  // toggle firmware Hebrew support (saved in EEPROM)
  HEB_SYNC,             // flip the firmware language flag (use when it is out of sync with macOS)
  SFT_SDF,              // Shift from the S+D+F combo
};

// S + D + F pressed together = Shift, held until the last of the three keys goes up.
const uint16_t PROGMEM sdf_combo[] = {KC_S, KC_D, KC_F, COMBO_END};
// LAlt + Bksp pressed together = FN layer, held until the last of the two keys goes up.
const uint16_t PROGMEM fn_combo[] = {KC_LALT, KC_BSPC, COMBO_END};
combo_t key_combos[] = {
  COMBO(sdf_combo, SFT_SDF),
  COMBO(fn_combo, MO(_FN)),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* BASE LAYER
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |                    |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | ESC  |   Q  |   W  |   E  |   R  |   T  |                    |   Y  |   U  |   I  |   O  |   P  | RAlt |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |LCtrl |   A  |   S  |   D  |   F  |   G  |-------.    ,-------|   H  |   J  |   K  |   L  |   ;  | Tab  |
 * |------+------+------+------+------+------|  NO   |    |  NO   |------+------+------+------+------+------|
 * |LGui  |   Z  |   X  |   C  |   V  |   B  |-------|    |-------|   N  |   M  |   ,  |   .  |   /  |LShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |  NO  | LAlt | MO(1)| / Space /       \ Enter\  |MO(2) | Bksp | RAlt |
 *   MO(1) + MO(2) together = Shift.   S + D + F together = Shift.   LAlt + Bksp together = FN.
 *                   |      |      |      |/       /         \      \ |      |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */

 [_BASE] = LAYOUT(
  KC_NO,    KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                       KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  KC_ESC,   KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_RALT,
  KC_LCTL,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_TAB,
  KC_LGUI,  KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_NO,    KC_NO,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_LSFT,
                              KC_NO,   KC_LALT, MO(_LAYER1), KC_SPC, KC_ENT, MO(_LAYER2), KC_BSPC, KC_RALT
),

/* LAYER 1 (Symbols)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |                    |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   {  |   }  |   [  |   ]  |   `  |                    |   +  |   !  |   @  |   #  |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |   '  |   "  |   \  |   |  |   ~  |-------.    ,-------|   -  |   $  |   %  |   ^  |      |      |
 * |------+------+------+------+------+------|  NO   |    |  NO   |------+------+------+------+------+------|
 * |      |   (  |   )  |  NO  |  NO  |   _  |-------|    |-------|   =  |   &  |   *  |   ?  |  NO  |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |      | /       /       \      \  |      |      |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
[_LAYER1] = LAYOUT(
  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  _______, KC_LCBR, KC_RCBR, KC_LBRC, KC_RBRC, KC_GRV,                    KC_PLUS, KC_EXLM, KC_AT,   KC_HASH, _______, _______,
  _______, KC_QUOT, KC_DQUO, KC_BSLS, KC_PIPE, KC_TILD,                   KC_MINS, KC_DLR,  KC_PERC, KC_CIRC, _______, _______,
  _______, KC_LPRN, KC_RPRN, KC_NO,   KC_NO,   KC_UNDS, KC_NO,   KC_NO,  KC_EQL,  KC_AMPR, KC_ASTR, KC_QUES, KC_NO,   _______,
                             _______, _______, _______, _______, _______, _______, _______, _______
),

/* LAYER 2 (Navigation + Numbers)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |                    |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  NO  |   1  |   2  |   3  |  NO  |                    | LGui | Home |  Up  | End  | PgUp |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  NO  |   4  |   5  |   6  |  NO  |-------.    ,-------|CapsLk| Left | Down |Right | PgDn |      |
 * |------+------+------+------+------+------|  NO   |    |  NO   |------+------+------+------+------+------|
 * |      |   0  |   7  |   8  |   9  |  NO  |-------|    |-------|  NO  |  NO  |  NO  |  NO  |  NO  |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |      | /       /       \      \  |      |      |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */

[_LAYER2] = LAYOUT(
  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  _______, KC_NO,   KC_1,    KC_2,    KC_3,    KC_NO,                     KC_LGUI, KC_HOME, KC_UP,   KC_END,  KC_PGUP, _______,
  _______, KC_NO,   KC_4,    KC_5,    KC_6,    KC_NO,                     KC_CAPS, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, _______,
  _______, KC_0,    KC_7,    KC_8,    KC_9,    KC_NO,   KC_NO,   KC_NO,  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   _______,
                             _______, _______, _______, _______, _______, _______, _______, _______
),

/* SHIFT LAYER (hold MO(1) and MO(2) together)
 * Same letters as BASE; the firmware holds Shift while this layer is on.
 * The letters are explicit, because transparent keys would give layer 2 and layer 1 keys.
 */
  [_SHIFT] = LAYOUT(
  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  _______, KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    _______,
  _______, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                      KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, _______,
  _______, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_NO,   KC_NO,  KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, _______,
                             _______, _______, _______, _______, _______, _______, _______, _______
  ),

/* FN LAYER (hold LAlt and Bksp together)
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |                    |  NO  |  NO  |  NO  |  NO  |  NO  |  NO  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  F1  |  F2  |  F3  |  F4  |  F5  |-------.    ,-------|  F6  |  F7  |  F8  |  F9  | F10  |      |
 * |------+------+------+------+------+------|  NO   |    |  NO   |------+------+------+------+------+------|
 * |      |  F11 |  F12 |      |      |      |-------|    |-------|HEB_FW|HEBSYN|      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |      | /       /       \      \  |      |      |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
  [_FN] = LAYOUT(
  KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,                     KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,
  _______, _______, _______, _______, _______, _______,                   _______, _______, _______, _______, _______, _______,
  _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                     KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  _______,
  _______, KC_F11,  KC_F12,  _______, _______, _______, KC_NO,   KC_NO,  HEB_FW,  HEB_SYNC, _______, _______, _______, _______,
                             _______, _______, _______, _______, _______, _______, _______, _______
  )
};

/* Firmware-only Hebrew support (for a Mac with Apple "Hebrew", without the custom "Hebrew EN" layout).
 *
 * Apple "Hebrew" types the full US layout while Caps Lock is on. So, when the firmware
 * thinks macOS is in Hebrew, it turns Caps Lock on while Shift or MO(1) is held:
 *   Shift + letter -> English capital,  MO(1) + key -> same symbol as in English.
 * Shift + , types ","  and  Shift + . types ";"  (same as the "Hebrew EN" layout).
 *
 * The keyboard cannot read the macOS input source. It flips its own flag on Ctrl+Space.
 * HEB_SYNC flips the flag by hand. HEB_FW turns the feature on/off (default off).
 */
typedef union {
  uint32_t raw;
  struct {
    bool heb_fw : 1;
  };
} user_config_t;

static user_config_t user_config;
static bool heb_lang     = false;  // firmware guess: macOS input source is Hebrew
static bool user_caps    = false;  // Caps Lock turned on by hand
static bool caps_wrapped = false;  // Caps Lock turned on by the firmware
static bool shift_held   = false;
static uint8_t shift_src = 0;      // who holds Shift: SRC_KEY | SRC_THUMBS | SRC_SDF
static bool layer1_on    = false;

void keyboard_post_init_user(void) { user_config.raw = eeconfig_read_user(); }

void eeconfig_init_user(void) {
  user_config.raw = 0;
  eeconfig_update_user(user_config.raw);
}

static void heb_update(void) {
  bool want = user_config.heb_fw && heb_lang && !user_caps && (shift_held || layer1_on);
  if (want != caps_wrapped) {
    tap_code(KC_CAPS);
    caps_wrapped = want;
  }
}

enum { SRC_KEY = 1, SRC_THUMBS = 2, SRC_SDF = 4 };

// One Shift for three sources. Shift goes down with the first source and up with the last.
// Caps Lock (Hebrew support) must change while Shift is up: before it goes down, after it goes up.
static void shift_set(uint8_t src, bool on) {
  uint8_t old = shift_src;
  if (on) shift_src |= src; else shift_src &= ~src;
  if (!old && shift_src) {
    shift_held = true;
    heb_update();
    register_code(KC_LSFT);
  } else if (old && !shift_src) {
    unregister_code(KC_LSFT);
    shift_held = false;
    heb_update();
  }
}

// MO(1) + MO(2) together turn the _SHIFT layer on, and the firmware holds Shift.
layer_state_t layer_state_set_user(layer_state_t state) {
  state     = update_tri_layer_state(state, _LAYER1, _LAYER2, _SHIFT);
  layer1_on = layer_state_cmp(state, _LAYER1);
  heb_update();
  shift_set(SRC_THUMBS, layer_state_cmp(state, _SHIFT));
  return state;
}

//SSD1306 OLED update loop, make sure to enable OLED_ENABLE=yes in rules.mk
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
  if (!is_keyboard_master())
    return OLED_ROTATION_180;  // flips the display 180 degrees if offhand
  return rotation;
}

// When you add source files to SRC in rules.mk, you can use functions.
const char *read_layer_state(void);
const char *read_logo(void);
void set_keylog(uint16_t keycode, keyrecord_t *record);
const char *read_keylog(void);
const char *read_keylogs(void);

bool oled_task_user(void) {
  if (is_keyboard_master()) {
    // If you want to change the display of OLED, you need to change here
    oled_write_ln(read_layer_state(), false);
    oled_write_ln(read_keylog(), false);
    oled_write_ln(read_keylogs(), false);
    oled_write_P(!user_config.heb_fw ? PSTR("Heb FW: off") : heb_lang ? PSTR("Heb FW: HE ") : PSTR("Heb FW: EN "), false);
  } else {
    oled_write(read_logo(), false);
  }
    return false;
}
#endif // OLED_ENABLE

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
#ifdef OLED_ENABLE
    set_keylog(keycode, record);
#endif
  }

  switch (keycode) {
    case HEB_FW:
      if (record->event.pressed) {
        user_config.heb_fw = !user_config.heb_fw;
        eeconfig_update_user(user_config.raw);
        heb_update();
      }
      return false;

    case HEB_SYNC:
      if (record->event.pressed) {
        heb_lang = !heb_lang;
        heb_update();
      }
      return false;

    case KC_CAPS:
      if (record->event.pressed) user_caps = !user_caps;
      return true;

    case KC_LSFT:
    case KC_RSFT:
      shift_set(SRC_KEY, record->event.pressed);
      return false;

    case SFT_SDF:
      shift_set(SRC_SDF, record->event.pressed);
      return false;

    case KC_SPC:
      // Ctrl+Space is the macOS "switch input source" shortcut.
      if (record->event.pressed && user_config.heb_fw && (get_mods() & MOD_MASK_CTRL) && !(get_mods() & ~MOD_MASK_CTRL)) {
        heb_lang = !heb_lang;
      }
      return true;

    case KC_COMM:
    case KC_DOT:
      // Hebrew + Shift: "," and ";" (with Caps Lock on, these are the unshifted , and ; keys).
      if (caps_wrapped && shift_held) {
        if (record->event.pressed) {
          uint8_t mods = get_mods();
          del_mods(MOD_MASK_SHIFT);
          send_keyboard_report();
          tap_code(keycode == KC_COMM ? KC_COMM : KC_SCLN);
          set_mods(mods);
          send_keyboard_report();
        }
        return false;
      }
      return true;
  }
  return true;
}
