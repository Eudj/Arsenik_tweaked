/* Copyright 2026 Eudj
 * Adaptation of Kanata Arsenik (Ergo-L) configuration for QMK / Lily58
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#include QMK_KEYBOARD_H

// ============================================================================
// Layers
// ============================================================================
// Default layers (switched via DF(...) on _LAYER_COMBO):
//   _BASE, _GAMING, _GAMING_ARROW
// Momentary layers (evaluated top-down in descending enum order):
//   _NAVIGATION, _SYMBOLS, _ALT_PRESSED, _LAYER_COMBO
enum layers {
    _BASE = 0,
    _GAMING,
    _GAMING_ARROW,
    _NAVIGATION,
    _SYMBOLS,
    _ALT_PRESSED,
    _LAYER_COMBO,
};

// ============================================================================
// Arsenik Tap-Hold & Layer Keycodes
// ============================================================================
// Right primary thumb (R1): Space on tap, Navigation on hold (200ms tap-hold)
#define NAV_SPC   LT(_NAVIGATION, KC_SPC)

// Left primary thumb (L4): Backspace on tap, LAlt + _ALT_PRESSED on hold (150ms tap-hold-press)
// Note: KC_LALT registration on hold is handled in `process_record_user`.
#define ALT_BSPC  LT(_ALT_PRESSED, KC_BSPC)

// Right inner-mid thumb (R2): Enter on tap, Symbols (AltGr) on hold (150ms tap-hold-press)
#define SYM_ENT   LT(_SYMBOLS, KC_ENT)

// Dedicated 1-key layer switch thumb (R4), also reachable via Alt+Sym or Sym+Alt chords
#define LYR_SW    MO(_LAYER_COMBO)

// ============================================================================
// Ergo-L PC Aliases (mirrors defalias/ergol_pc.kbd)
// ============================================================================
// Navigation shortcuts (sent to OS running Ergo-L)
#define ERGO_ALL  LCTL(KC_A)      // Ctrl+A (Select All)
#define ERGO_SAV  LCTL(KC_S)      // Ctrl+S (Save)
#define ERGO_CLS  LCTL(KC_T)      // Ctrl+W (Close Tab)
#define ERGO_RDO  LCTL(KC_P)      // Ctrl+Y (Redo)
#define ERGO_CPY  LCTL(KC_W)      // Ctrl+C (Copy)

#ifdef ERGOL_ISO_ANGLE_MOD
  // Matches Windows Ergo-L ISO ("angle mod") driver & defalias/ergol_pc.kbd
  #define ERGO_NDO  LCTL(KC_NUBS) // Ctrl+Z (Undo)
  #define ERGO_CUT  LCTL(KC_Z)    // Ctrl+X (Cut)
  #define ERGO_PST  LCTL(KC_C)    // Ctrl+V (Paste)
#else
  // Matches standard Ergo-L ANSI / ortholinear driver
  #define ERGO_NDO  LCTL(KC_Z)    // Ctrl+Z (Undo)
  #define ERGO_CUT  LCTL(KC_X)    // Ctrl+X (Cut)
  #define ERGO_PST  LCTL(KC_V)    // Ctrl+V (Paste)
#endif

// Navigation numpad punctuation (Ergo-L scancodes)
#define ERGO_SLSH RALT(KC_L)      // '/'
#define ERGO_MINS RALT(KC_K)      // '-'
#define ERGO_COMM KC_DOT          // ',' on Ergo-L
#define ERGO_DOT  KC_N            // '.' on Ergo-L

// ============================================================================
// Keymaps
// ============================================================================
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* _BASE (mirrors deflayer/base_lt.kbd)
     *
     * Outer columns: Esc / Tab / Shift / Ctrl (left), Bspc / Del / Shift / Ctrl (right)
     * Inner bottom keys: KC_NUBS (< / Ergo-L Z) next to B, KC_GRV next to N
     * Thumbs (L1..L4 | R1..R4):
     *   Left : [ LAlt ] [ LSft ] [ LGui/Super ] [ Bspc/Alt ]
     *   Right: [ Spc/Nav ] [ Ent/Sym ] [ RSft ] [ LayerSw  ]
     *   - Space/Nav is on the right primary thumb (R1)
     *   - LSft & RSft are symmetrically placed on L2 & R3 (in addition to pinky shifts)
     *   - Super (LGui) is on L3 for frequent shortcuts
     *   - LayerSw (R4) gives 1-key access to _LAYER_COMBO (Alt+Sym / Sym+Alt also work)
     */
    [_BASE] = LAYOUT(
        KC_ESC,   KC_1,   KC_2,    KC_3,    KC_4,    KC_5,                                  KC_6,    KC_7,    KC_8,    KC_9,   KC_0,    KC_BSPC,
        KC_TAB,   KC_Q,   KC_W,    KC_E,    KC_R,    KC_T,                                  KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,    KC_DEL,
        KC_LSFT,  KC_A,   KC_S,    KC_D,    KC_F,    KC_G,                                  KC_H,    KC_J,    KC_K,    KC_L,   KC_SCLN, KC_RSFT,
        KC_LCTL,  KC_Z,   KC_X,    KC_C,    KC_V,    KC_B,    KC_NUBS,             KC_GRV,  KC_N,    KC_M,    KC_COMM, KC_DOT, KC_SLSH, KC_RCTL,
                                   KC_LALT, KC_LSFT, KC_LGUI, ALT_BSPC,            NAV_SPC, SYM_ENT, KC_RSFT, LYR_SW
    ),

    /* _GAMING (mirrors deflayer/gaming.kbd)
     *
     * - Plain KC_SPC on left primary thumb (L4) AND right primary thumb (R1) — zero tap-hold lag
     * - Plain KC_LALT on L3 next to Space; KC_LGUI tucked on L1 to avoid accidental Win-key hits
     * - SYM_ENT kept on R2 (Enter / Symbols); LYR_SW on R4 to switch back easily
     */
    [_GAMING] = LAYOUT(
        KC_ESC,   KC_1,   KC_2,    KC_3,    KC_4,    KC_5,                                  KC_6,    KC_7,    KC_8,    KC_9,   KC_0,    KC_BSPC,
        KC_TAB,   KC_Q,   KC_W,    KC_E,    KC_R,    KC_T,                                  KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,    KC_DEL,
        KC_LSFT,  KC_A,   KC_S,    KC_D,    KC_F,    KC_G,                                  KC_H,    KC_J,    KC_K,    KC_L,   KC_SCLN, KC_RSFT,
        KC_LCTL,  KC_Z,   KC_X,    KC_C,    KC_V,    KC_B,    KC_NUBS,             KC_GRV,  KC_N,    KC_M,    KC_COMM, KC_DOT, KC_SLSH, KC_RCTL,
                                   KC_LGUI, KC_LSFT, KC_LALT, KC_SPC,              KC_SPC,  SYM_ENT, KC_RSFT, LYR_SW
    ),

    /* _GAMING_ARROW (mirrors deflayer/gaming_arrow.kbd)
     *
     * - ESDF mapped to Arrow keys, surrounding keys remapped to QWERTY for Ergo-L OS
     * - Plain KC_SPC on left & right primary thumbs; SYM_ENT on R2; LYR_SW on R4
     */
    [_GAMING_ARROW] = LAYOUT(
        KC_ESC,   KC_1,   KC_2,    KC_3,    KC_4,    KC_5,                                  KC_6,    KC_7,    KC_8,    KC_9,   KC_0,    KC_BSPC,
        KC_TAB,   KC_Q,   KC_T,    KC_UP,   KC_J,    KC_K,                                  KC_P,    KC_SCLN, KC_L,    KC_O,   KC_R,    KC_DEL,
        KC_LSFT,  KC_A,   KC_LEFT, KC_DOWN, KC_RGHT, KC_COMM,                               KC_M,    KC_Y,    KC_SLSH, KC_H,   KC_E,    KC_RSFT,
        KC_LCTL,  KC_Z,   KC_W,    KC_C,    KC_V,    KC_B,    KC_NUBS,             KC_GRV,  KC_F,    KC_U,    KC_S,    KC_DOT, KC_G,    KC_RCTL,
                                   KC_LGUI, KC_LSFT, KC_LALT, KC_SPC,              KC_SPC,  SYM_ENT, KC_RSFT, LYR_SW
    ),

    /* _NAVIGATION (mirrors deflayer/navigation.kbd)
     *
     * - Top row: Super+1..0 (workspace / taskbar shortcuts)
     * - Left: ESDF arrows, Home/End/PgUp/PgDn, Tab/S-Tab, Ergo-L Ctrl-A/Z/Y/X/C/V
     * - Right: NumPad (789 / 4560 / 123 + Ergo-L / - , .)
     * - Thumbs: L4 -> Delete, R2 -> Escape
     */
    [_NAVIGATION] = LAYOUT(
        _______,  LGUI(KC_1), LGUI(KC_2), LGUI(KC_3), LGUI(KC_4), LGUI(KC_5),                            LGUI(KC_6), LGUI(KC_7), LGUI(KC_8), LGUI(KC_9), LGUI(KC_0), _______,
        _______,  KC_TAB,     KC_HOME,    KC_UP,      KC_END,     KC_PGUP,                               ERGO_SLSH,  KC_7,       KC_8,       KC_9,       _______,    _______,
        _______,  ERGO_ALL,   KC_LEFT,    KC_DOWN,    KC_RGHT,    KC_PGDN,                               ERGO_MINS,  KC_4,       KC_5,       KC_6,       KC_0,       _______,
        _______,  ERGO_RDO,   ERGO_CUT,   ERGO_CPY,   ERGO_PST,   S(KC_TAB), ERGO_NDO,          _______, ERGO_COMM,  KC_1,       KC_2,       KC_3,       ERGO_DOT,   _______,
                                          _______,    _______,    _______,   KC_DEL,            _______, KC_ESC,     _______,    _______
    ),

    /* _SYMBOLS (mirrors deflayer/symbols_noop.kbd)
     *
     * - Sends AltGr (RALT) + key for the 3x10 Ergo-L grid, numbers, KC_NUBS, and Space
     * - Holding L4 while in _SYMBOLS opens _LAYER_COMBO (classic Sym+Alt chord)
     */
    [_SYMBOLS] = LAYOUT(
        _______,  RALT(KC_1), RALT(KC_2), RALT(KC_3), RALT(KC_4), RALT(KC_5),                                 RALT(KC_6),  RALT(KC_7), RALT(KC_8),    RALT(KC_9),   RALT(KC_0),    XXXXXXX,
        _______,  RALT(KC_Q), RALT(KC_W), RALT(KC_E), RALT(KC_R), RALT(KC_T),                                 RALT(KC_Y),  RALT(KC_U), RALT(KC_I),    RALT(KC_O),   RALT(KC_P),    _______,
        _______,  RALT(KC_A), RALT(KC_S), RALT(KC_D), RALT(KC_F), RALT(KC_G),                                 RALT(KC_H),  RALT(KC_J), RALT(KC_K),    RALT(KC_L),   RALT(KC_SCLN), _______,
        _______,  RALT(KC_Z), RALT(KC_X), RALT(KC_C), RALT(KC_V), RALT(KC_B), RALT(KC_NUBS),         _______, RALT(KC_N),  RALT(KC_M), RALT(KC_COMM), RALT(KC_DOT), RALT(KC_SLSH), _______,
                                          _______,    _______,    _______,    LYR_SW,                RALT(KC_SPC), _______, _______,   _______
    ),

    /* _ALT_PRESSED (mirrors deflayer/alt_pressed.kbd)
     *
     * - Active while holding ALT_BSPC (L4), which also holds KC_LALT
     * - Q -> KC_F4 (sends Alt+F4 since LAlt is already held -> @kill)
     * - Holding R2 while in _ALT_PRESSED opens _LAYER_COMBO (classic Alt+Sym chord)
     */
    [_ALT_PRESSED] = LAYOUT(
        _______,  _______, _______, _______, _______, _______,                               _______, _______, _______, _______, _______, _______,
        _______,  KC_F4,   _______, _______, _______, _______,                               _______, _______, _______, _______, _______, _______,
        _______,  _______, _______, _______, _______, _______,                               _______, _______, _______, _______, _______, _______,
        _______,  _______, _______, _______, _______, _______, _______,             _______, _______, _______, _______, _______, _______, _______,
                                    _______, _______, _______, _______,             _______, LYR_SW,  _______, _______
    ),

    /* _LAYER_COMBO (mirrors deflayer/layer_combo.kbd)
     *
     * - Activated via dedicated thumb R4 (LYR_SW), OR classic Alt+Sym / Sym+Alt chords
     * - 1 -> Base, 2 -> Gaming, 3 -> Gaming-Arrow
     * - Top-right (Bspc) -> QK_BOOT (bootloader for flashing firmware; replaces Kanata lrld)
     */
    [_LAYER_COMBO] = LAYOUT(
        _______,  DF(_BASE), DF(_GAMING), DF(_GAMING_ARROW), _______, _______,                               _______, _______, _______, _______, _______, QK_BOOT,
        _______,  _______,   _______,     _______,           _______, _______,                               _______, _______, _______, _______, _______, _______,
        _______,  _______,   _______,     _______,           _______, _______,                               _______, _______, _______, _______, _______, _______,
        _______,  _______,   _______,     _______,           _______, _______, _______,             _______, _______, _______, _______, _______, _______, _______,
                                          _______,           _______, _______, _______,             _______, _______, _______, _______
    ),
};

// ============================================================================
// Per-Key Tap-Hold Behavior (mirrors Kanata tap-hold vs tap-hold-press)
// ============================================================================
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case NAV_SPC:
            return 200; // Kanata long_hold_timeout
        case ALT_BSPC:
        case SYM_ENT:
            return 150; // Kanata hold_timeout
        default:
            return TAPPING_TERM;
    }
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case ALT_BSPC:
        case SYM_ENT:
            return true;  // Kanata tap-hold-press: trigger hold immediately on chord
        case NAV_SPC:
        default:
            return false; // Kanata tap-hold: require full 200ms hold (safe for fast space rolls)
    }
}

// ============================================================================
// Custom Keycode Processing: ALT_BSPC holds LAlt + _ALT_PRESSED simultaneously
// ============================================================================
static bool alt_bspc_held = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case ALT_BSPC:
            if (record->tap.count == 0) {
                if (record->event.pressed) {
                    register_code(KC_LALT);
                    alt_bspc_held = true;
                } else if (alt_bspc_held) {
                    unregister_code(KC_LALT);
                    alt_bspc_held = false;
                }
            }
            return true; // Let QMK still handle _ALT_PRESSED layer & KC_BSPC tap
    }
    return true;
}

// ============================================================================
// OLED Display (mirrors Kanata layer tray icons + live modifiers & legend)
// ============================================================================
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    if (!is_keyboard_master()) {
        return OLED_ROTATION_180; // Standard Lily58 slave OLED orientation
    }
    return rotation;
}

static void render_master_oled(void) {
    uint8_t base_layer   = get_highest_layer(default_layer_state);
    uint8_t active_layer = get_highest_layer(layer_state);
    uint8_t mods         = get_mods() | get_oneshot_mods();
    bool    caps         = host_keyboard_led_state().caps_lock;

    // Line 0 (21 chars): Active Base Mode
    oled_set_cursor(0, 0);
    oled_write_P(PSTR("MODE: "), false);
    switch (base_layer) {
        case _GAMING:
            oled_write_P(PSTR(" GAMING        "), true);
            break;
        case _GAMING_ARROW:
            oled_write_P(PSTR(" GAMING-ARROW  "), true);
            break;
        case _BASE:
        default:
            oled_write_P(PSTR("BASE           "), false);
            break;
    }

    // Line 1 (21 chars): Active Momentary Overlay Layer
    oled_set_cursor(0, 1);
    oled_write_P(PSTR("LYR : "), false);
    switch (active_layer) {
        case _LAYER_COMBO:
            oled_write_P(PSTR(" LAYER-COMBO   "), true);
            break;
        case _ALT_PRESSED:
            oled_write_P(PSTR(" ALT-PRESSED   "), true);
            break;
        case _SYMBOLS:
            oled_write_P(PSTR(" SYMBOLS       "), true);
            break;
        case _NAVIGATION:
            oled_write_P(PSTR(" NAVIGATION    "), true);
            break;
        default:
            oled_write_P(PSTR("---            "), false);
            break;
    }

    // Line 2 (21 chars): Active Modifiers
    oled_set_cursor(0, 2);
    oled_write_P(PSTR("MODS: "), false);
    oled_write_P(PSTR("SFT"), (mods & MOD_MASK_SHIFT) != 0);
    oled_write_P(PSTR(" "), false);
    oled_write_P(PSTR("CTL"), (mods & MOD_MASK_CTRL) != 0);
    oled_write_P(PSTR(" "), false);
    oled_write_P(PSTR("ALT"), (mods & MOD_MASK_ALT) != 0);
    oled_write_P(PSTR(" "), false);
    oled_write_P(PSTR("GUI"), (mods & MOD_MASK_GUI) != 0);

    // Line 3 (21 chars): Caps Lock + Layout Tag
    oled_set_cursor(0, 3);
    oled_write_P(caps ? PSTR("CAPS") : PSTR("    "), caps);
    oled_write_P(PSTR("  Arsenik Ergo-L "), false);
}

static void render_slave_oled(void) {
    uint8_t active_layer = get_highest_layer(layer_state);

    if (active_layer == _LAYER_COMBO) {
        // Live cheat sheet while holding Layer Switch (R4 or Alt+Sym)
        oled_set_cursor(0, 0);
        oled_write_P(PSTR(" == SWITCH LAYER ==  "), true);
        oled_set_cursor(0, 1);
        oled_write_P(PSTR(" 1:BASE   2:GAMING   "), false);
        oled_set_cursor(0, 2);
        oled_write_P(PSTR(" 3:GAMING-ARROW      "), false);
        oled_set_cursor(0, 3);
        oled_write_P(PSTR(" BSPC: BOOTLOADER    "), false);
    } else {
        oled_set_cursor(0, 0);
        oled_write_P(PSTR("   Lily58 Arsenik    "), false);
        oled_set_cursor(0, 1);
#ifdef ERGOL_ISO_ANGLE_MOD
        oled_write_P(PSTR("  Ergo-L (ISO Mod)   "), false);
#else
        oled_write_P(PSTR("  Ergo-L (Standard)  "), false);
#endif
        oled_set_cursor(0, 2);
        oled_write_P(PSTR("---------------------"), false);
        oled_set_cursor(0, 3);
        oled_write_P(PSTR(" R4+1/2/3: Layer Sw  "), false);
    }
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_master_oled();
    } else {
        render_slave_oled();
    }
    return false;
}

#endif // OLED_ENABLE
