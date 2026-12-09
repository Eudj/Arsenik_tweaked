# Lily58 Arsenik (Ergo-L) QMK Keymap - Build Rules

OLED_ENABLE = yes
LTO_ENABLE  = yes   # Link-Time Optimization: keeps firmware small for Pro Micro (ATmega32U4)

# Disable unused features to save flash space on ATmega32U4
BOOTMAGIC_ENABLE  = yes
MOUSEKEY_ENABLE   = no
EXTRAKEY_ENABLE   = yes  # Media / system keys if you add them later
CONSOLE_ENABLE    = no
COMMAND_ENABLE    = no
RGBLIGHT_ENABLE   = no
BACKLIGHT_ENABLE  = no
AUDIO_ENABLE      = no
