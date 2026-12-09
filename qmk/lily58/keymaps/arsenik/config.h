/* Copyright 2026 Eudj
 * Adapted from Arsenik Kanata configuration for Lily58 (Ergo-L)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 */

#pragma once

// ============================================================================
// Split Keyboard & OLED Configuration
// ============================================================================

// Use left half as master by default (change to MASTER_RIGHT or EE_HANDS if needed)
#define MASTER_LEFT

// Sync layer, modifier, and Caps Lock states to the slave half OLED
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_MODS_ENABLE
#define SPLIT_LED_STATE_ENABLE

// Turn off OLED after 60 seconds of inactivity to prevent burn-in
#define OLED_TIMEOUT 60000

// ============================================================================
// Tap-Hold Timing (mirrors Kanata `defvar` timings)
// ============================================================================
// Kanata reference:
//   tap_timeout       150 -> QUICK_TAP_TERM 150
//   hold_timeout      150 -> TAPPING_TERM 150 (ALT_BSPC, SYM_ENT)
//   long_hold_timeout 200 -> per-key TAPPING_TERM 200 (NAV_SPC)
//   tap-hold-press        -> per-key HOLD_ON_OTHER_KEY_PRESS (ALT_BSPC, SYM_ENT)

#define TAPPING_TERM 150
#define TAPPING_TERM_PER_KEY
#define QUICK_TAP_TERM 150
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// ============================================================================
// Ergo-L OS Driver Variant Toggle
// ============================================================================
// Keep this enabled if your OS uses the Ergo-L ISO ("angle mod") driver where
// KC_NUBS (<) = Z, KC_Z = X, KC_C = V (matches your Kanata `ergol_pc.kbd`).
//
// If you switch your OS to the standard Ergo-L ANSI / ortholinear driver
// (where KC_Z = Z, KC_X = X, KC_V = V), comment out the line below so the
// Navigation layer Undo/Cut/Paste shortcuts match automatically.
#define ERGOL_ISO_ANGLE_MOD
