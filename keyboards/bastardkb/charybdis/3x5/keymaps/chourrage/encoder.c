#include QMK_KEYBOARD_H
#include "keycodes.h"

// #if defined(ENCODER_MAP_ENABLE)
// const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
//     [_COLEMAK] =   { ENCODER_CCW_CW(KC_PGUP, KC_PGDN)},
//     // [_COLEMAK] =   { ENCODER_CCW_CW(ALT_TAB, LSFT(ALT_TAB))},
//     [_NUMNAV] =  { ENCODER_CCW_CW(LSFT(KC_LEFT), LSFT(KC_RIGHT))},
//     [_SYMBOLS] =  { ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
//     [_FUNC] =  { ENCODER_CCW_CW(RGB_VAD, RGB_VAI)}
// };
// #endif

#define APP_HOLD 1250
#ifdef MAC
#define APP_MOD KC_LGUI
#endif
#ifndef MAC
#define APP_MOD KC_LALT
#endif

enum custom_keycodes {
  NEXT_APP  = SAFE_RANGE,
  PREV_APP,
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][1][2] = {
//     [_COLEMAK] =   { ENCODER_CCW_CW(KC_PGUP, KC_PGDN)},
    [_COLEMAK] =   { ENCODER_CCW_CW(KC_WH_U, KC_WH_D)},
    // [_COLEMAK] =  { ENCODER_CCW_CW(PREV_APP, NEXT_APP)},
    [_NUMNAV] =  { ENCODER_CCW_CW(LSFT(KC_LEFT), LSFT(KC_RIGHT))},
    [_SYMBOLS] =  { ENCODER_CCW_CW(KC_WH_L, KC_WH_R)},
    [_FUNC] =  { ENCODER_CCW_CW(RGB_VAD, RGB_VAI)},
    [_GAME] =  { ENCODER_CCW_CW(KC_WH_L, KC_WH_R)}
};
#endif

bool is_alt_tab_active = false;
uint16_t alt_tab_timer = 0;

void matrix_scan_user(void) {
  if (is_alt_tab_active) {
    if (timer_elapsed(alt_tab_timer) > APP_HOLD) {
      unregister_code(APP_MOD);
      is_alt_tab_active = false;
    }
  }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode){
        case NEXT_APP:
            if (record->event.pressed) {
                if (!is_alt_tab_active) {
                    is_alt_tab_active = true;
                    register_code(APP_MOD);
                }
                register_code(KC_TAB);
                alt_tab_timer = timer_read();
            } else {
                unregister_code(KC_TAB);
            }
            break;
        case PREV_APP:
            if (record->event.pressed) {
                if (!is_alt_tab_active) {
                    is_alt_tab_active = true;
                    register_code(APP_MOD);
                }
                register_code(KC_LSFT);
                register_code(KC_TAB);
                alt_tab_timer = timer_read();
            } else {
                unregister_code(KC_TAB);
                unregister_code(KC_LSFT);
            }
            break;
        return false;
     }
  return true;
}