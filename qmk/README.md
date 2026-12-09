# Arsenik (Ergo-L) QMK Keymap for Lily58

This is a QMK adaptation of your Kanata Arsenik configuration (`kanata.kbd`, `defalias/ergol_pc.kbd`, and `deflayer/*.kbd`), tailored for the **Lily58** (`lily58/rev1`) with split OLED displays.

## Files

- `lily58/keymaps/arsenik/keymap.c` — All 7 layers, per-key tap-hold tuning, `ALT_BSPC` dual-hold handler, and Master/Slave OLED rendering.
- `lily58/keymaps/arsenik/config.h` — Tap-hold timings, split sync flags, OLED timeout, and the `ERGOL_ISO_ANGLE_MOD` toggle.
- `lily58/keymaps/arsenik/rules.mk` — Enables OLED and LTO while trimming unused features to fit comfortably on ATmega32U4 (Pro Micro) or RP2040.

---

## Layout Overview

### `_BASE` (Default Typing Layer)

Outer columns match your preferred classic modifier order (`Esc`, `Tab`, `Shift` above `Ctrl` on the left; mirrored `Bspc`, `Del`, `Shift`, `Ctrl` on the right).

```text
Left Half                                              Right Half
+-----+-----+-----+-----+-----+-----+                  +-----+-----+-----+-----+-----+-----+
| Esc |  1  |  2  |  3  |  4  |  5  |                  |  6  |  7  |  8  |  9  |  0  |Bspc |
+-----+-----+-----+-----+-----+-----+                  +-----+-----+-----+-----+-----+-----+
| Tab |  Q  |  W  |  E  |  R  |  T  |                  |  Y  |  U  |  I  |  O  |  P  | Del |
+-----+-----+-----+-----+-----+-----+                  +-----+-----+-----+-----+-----+-----+
|LSft |  A  |  S  |  D  |  F  |  G  |                  |  H  |  J  |  K  |  L  |  ;  |RSft |
+-----+-----+-----+-----+-----+-----+-----+      +-----+-----+-----+-----+-----+-----+-----+
|LCtl |  Z  |  X  |  C  |  V  |  B  |  <  |      |  `  |  N  |  M  |  ,  |  .  |  /  |RCtl |
+-----+-----+-----+-----+-----+-----+-----+      +-----+-----+-----+-----+-----+-----+-----+
                  |LAlt |LSft |Super|Alt/ |      |Nav/ |Sym/ |RSft |LyrSw|
                  |     |     |     |Bspc |      |Spc  |Ent  |     |     |
                  +-----+-----+-----+-----+      +-----+-----+-----+-----+
                    L1    L2    L3    L4           R1    R2    R3    R4
```

**Thumb Cluster Design (`L1..L4` | `R1..R4`):**
- **`R1` (`NAV_SPC`)**: Right primary thumb — **Space** on tap, **`_NAVIGATION`** on hold (`200ms` tap-hold, safe for fast rolls).
- **`L4` (`ALT_BSPC`)**: Left primary thumb — **Backspace** on tap, **`LAlt` + `_ALT_PRESSED`** on hold (`150ms` tap-hold-press; `Alt + Q` sends `Alt+F4`).
- **`R2` (`SYM_ENT`)**: Right inner-mid thumb — **Enter** on tap, **`_SYMBOLS` (AltGr)** on hold (`150ms` tap-hold-press).
- **`L3` (`KC_LGUI`)**: Left inner-mid thumb — **Super / Win** key for frequent shortcuts.
- **`L2` & `R3` (`KC_LSFT` / `KC_RSFT`)**: **Symmetrical thumb Shift** keys so you can test thumb-shift while keeping pinky Shifts on the outer columns.
- **`R4` (`LYR_SW`)**: Dedicated 1-key **Layer Switch** (`MO(_LAYER_COMBO)`). Hold `R4` with your right thumb and tap `1`, `2`, or `3` with your left hand.
- **`L1` (`KC_LALT`)**: Plain Left Alt (no tap-hold delay).

> **Classic chords still work too:** Holding `Alt + Sym` (`L4 + R2`) or `Sym + Alt` (`R2 + L4`) also opens `_LAYER_COMBO`, just like in Kanata.

---

### `_GAMING` & `_GAMING_ARROW`

- **`L4`** becomes plain **`KC_SPC`** (left thumb Spacebar, zero tap-hold delay).
- **`R1`** becomes plain **`KC_SPC`** too (so chatting with your right thumb never triggers `_NAVIGATION`).
- **`L3`** becomes plain **`KC_LALT`** next to Spacebar, while **`KC_LGUI`** moves to **`L1`** so you don't accidentally hit the Windows key mid-game.
- **`_GAMING_ARROW`** remaps ESDF to arrow keys and the surrounding keys to QWERTY under your Ergo-L OS layout (exact port of `deflayer/gaming_arrow.kbd`).

---

### Layer Switching (`_LAYER_COMBO`)

Hold **`R4` (`LYR_SW`)** (or the `Alt+Sym` / `Sym+Alt` chord) and press:
- **`1`** -> `_BASE`
- **`2`** -> `_GAMING`
- **`3`** -> `_GAMING_ARROW`
- **`Bspc` (top-right)** -> `QK_BOOT` (enters bootloader for flashing new firmware; replaces Kanata's `lrld`)

---

## Kanata to QMK Feature Mapping

| Kanata Feature | QMK Equivalent |
|---|---|
| `tap_timeout 150` | `QUICK_TAP_TERM 150` in `config.h` |
| `hold_timeout 150` (`alt`, `sym`) | `get_tapping_term()` = `150` for `ALT_BSPC` & `SYM_ENT` |
| `long_hold_timeout 200` (`nav`) | `get_tapping_term()` = `200` for `NAV_SPC` |
| `tap-hold-press` (`alt`, `sym`) | `get_hold_on_other_key_press()` = `true` |
| `tap-hold` (`nav`) | `get_hold_on_other_key_press()` = `false` |
| `(multi lalt (layer-while-held alt-pressed))` | `LT(_ALT_PRESSED, KC_BSPC)` + `process_record_user()` |
| `icon-match-layer-name` tray icons | Split OLED display (Master: mode/layer/mods/caps; Slave: badge + live layer-switch cheat sheet) |

---

## Ergo-L ISO vs. Standard (ANSI/Ortho) Note

In `config.h`, `#define ERGOL_ISO_ANGLE_MOD` is enabled by default to match your current Windows Ergo-L ISO ("angle mod") driver (`defalias/ergol_pc.kbd`, where `KC_NUBS` = `Z`, `KC_Z` = `X`, `KC_C` = `V`).

If you later switch your OS to the standard non-angle-mod Ergo-L driver (since a columnar Lily58 does not need angle mod), simply comment out `#define ERGOL_ISO_ANGLE_MOD` in `config.h` so `ERGO_NDO`, `ERGO_CUT`, and `ERGO_PST` on `_NAVIGATION` automatically use `Ctrl+Z`, `Ctrl+X`, and `Ctrl+V`.

---

## How to Build & Flash

1. Install QMK MSYS (on Windows) and run `qmk setup` if you haven't already.
2. Copy the `arsenik` keymap folder into your `qmk_firmware` repository:
   ```powershell
   Copy-Item -Recurse ".\qmk\lily58\keymaps\arsenik" "$HOME\qmk_firmware\keyboards\lily58\keymaps\arsenik"
   ```
3. Compile the firmware:
   ```powershell
   qmk compile -kb lily58/rev1 -km arsenik
   ```
   *(If you use an RP2040 controller like Helios/Sea-Picro/Liatris, append `-e CONVERT_TO=helios` or your board's converter flag.)*
4. Flash both halves (connect one half at a time via USB):
   ```powershell
   qmk flash -kb lily58/rev1 -km arsenik
   ```
