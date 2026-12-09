/*
Copyright 2019 @foostan
Copyright 2020 Drashna Jaelre <@drashna>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H
#include "os_detection.h"  // Detect OS Mode automatically

// ###############################################################
// Layer Definition
// ###############################################################

enum layers {
    // ---------------------------------------------------------------
    // Base Layers
    // ---------------------------------------------------------------
    // BASE layers (e.g., Split, Typing, Standard, Gaming) must always be the lowest numbered layers.
    _QWERTY_3R,  // QWERTY 3 Row layer
    /** _QWERTY_4R,  // QWERTY 4 Row layer */
    /** _QWERTY_STD,  // Standard QWERTY Layer (Base): Uses only basic keycodes. */
    // ---------------------------------------------------------------
    // Overlay Layers - Modify some parts of the base layer
    // ---------------------------------------------------------------
    _TYPING,    // Typing Layer (Base): Disable all HRMs.
    _GAMING,   // Gaming Layer
    _SYMBOL,   // Symbols Layer
    _NAVIGATE, // Navigation Layer
    _NUMBER,   // Number/Numpad Layer (Split Layout)
    _CURSOR,   // Cursor Layer
    _MOUSE,    // Mouse Layer
    // ---------------------------------------------------------------
    // Shared Layers - accessed from Base and Overlay Layers
    // ---------------------------------------------------------------
    // NOTE: _FUNCTION and MAGIC must be placed as the last layers.
    // Refer to QMK's layer doc beginners guide:
    // https://docs.qmk.fm/feature_layers#beginners
    _FUNCTION,    // Function Layer (Split Layout). Hint: It's a combination of Function, Magic and Lower Layers in MoErgo
    _MAGIC,       // Magic Layer (Split Layout). Hint: It mimics MoErgo's Magic Layer
};

// ###############################################################
// Helper Functions
// ###############################################################

// ---------------------------------------------------------------
// Detect OS Mode (Windows or MacOS) based on CG_TOGG
// ---------------------------------------------------------------

// CG_TOGG / keymap_config.swap_lctl_lgui is being used as the MAC/WIN mode indicator.
bool is_windows_mode(void) {
    // return true: Windows/linux, return false: MacOS/IoS
    return !keymap_config.swap_lctl_lgui;
}

// detect the host OS and do something accordingly
bool process_detected_host_os_kb(os_variant_t detected_os) {
    if (!process_detected_host_os_user(detected_os)) {
        return false;
    }
    switch (detected_os) {
        case OS_MACOS:
        case OS_IOS:
            // Do something if OS is MacOS or iOS
            /** rgb_matrix_set_color_all(RGB_BLUE); */
            break;
        case OS_WINDOWS:
        case OS_LINUX:
            // Do something if OS is Windows or Linux/Androi
            /** rgb_matrix_set_color_all(RGB_RED); */
            break;
        case OS_UNSURE:
        default:
            // OS detection failed
            /** rgb_matrix_set_color_all(RGB_RED); */
            break;
    }

    return true;
}

// ---------------------------------------------------------------
// Trun on Num Lock by default
// ---------------------------------------------------------------
// turn on NUMLOCK by default
void numlock_on(void) {
    if (!host_keyboard_led_state().num_lock) {
        tap_code(KC_NUM_LOCK);
    }
}

// global variables for the numlock_on func
static bool numlock_pending = false;
static uint16_t numlock_timer = 0;
#define NUMLOCK_STARTUP_DELAY 1000

// ---------------------------------------------------------------
// Keyboard Post Init
// ---------------------------------------------------------------

/** This function runs "exactly" once when the keyboard is powered on or reset. */
void keyboard_post_init_user(void) {
    // Wait until the host connection is established before
    // attempting to enable Num Lock.
    numlock_pending = true;
    numlock_timer = timer_read();
}

// ---------------------------------------------------------------
// Define Aliases
// ---------------------------------------------------------------
// ------- Define Aliases: Layers  -------
// (Base) QWERTY 3-Row Layout
#define TT_BASE TT(_QWERTY_3R)
#define TG_BASE TG(_QWERTY_3R)
#define DF_BASE DF(_QWERTY_3R)
// (Base) QWERTY 6-Row Layout
/** #define LT_STD  LT(_BASE_STD, KC_4) */
/** #define TT_STD  TT(_BASE_STD) */
/** #define TG_STD  TG(_BASE_STD) */
/** #define DF_STD  DF(_BASE_STD) */
// Typing Layer
#define TT_TYP   TT(_TYPING)
#define TG_TYP   TG(_TYPING)
// Gaming Layer
#define TT_GAME  TT(_GAMING)
#define TG_GAME  TG(_GAMING)
// -- Thumb Layers --
// Symbol Layer
#define LT_SYM  LT(_SYMBOL, KC_ENT)
#define TT_SYM  TT(_SYMBOL)
#define TG_SYM  TG(_SYMBOL)
// Navigation Layer
#define LT_NAV   LT(_NAVIGATE, KC_SPC)
#define MO_NAV   MO(_NAVIGATE)
#define TT_NAV   TT(_NAVIGATE)
#define TG_NAV   TG(_NAVIGATE)
// Number Layer
#define LT_NUM   LT(_NUMBER, KC_TAB)
#define TT_NUM   TT(_NUMBER)
#define TG_NUM   TG(_NUMBER)
// Cursor Layer
#define LT_CSR   LT(_CURSOR, KC_ESC)
#define MO_CSR   MO(_CURSOR)
#define TT_CSR   TT(_CURSOR)
#define TG_CSR   TG(_CURSOR)
// Mouse Layer
#define LT_MSE   LT(_MOUSE, KC_INS)
#define MO_MSE   MO(_MOUSE)
#define TT_MSE   TT(_MOUSE)
#define TG_MSE   TG(_MOUSE)
// Function Layer
#define LT_FN   LT(_FUNCTION, KC_ESC)
#define MO_FN   MO(_FUNCTION)
#define TT_FN   TT(_FUNCTION)
#define TG_FN   TG(_FUNCTION)
// Magic Layer
#define MO_MGC   MO(_MAGIC)
#define TT_MGC   TT(_MAGIC)
#define TG_MGC   TG(_MAGIC)

// ------- Define Aliases: Mod-Tap Keys  -------
#define MT_LSFT MT(MOD_LSFT,KC_LBRC)
#define MT_RSFT MT(MOD_RSFT,KC_RBRC)
#define MT_RALT MT(MOD_RALT,KC_TAB)

// ------- Define Aliases: Sticky Keys  -------
// Sticky keys remain active until the next key is pressed.
// They are useful for one-handed typing, e.g., first letter capital.
// Sticky Mods (OSM)
#define ST_LSFT OSM(MOD_LSFT)
#define ST_RSFT OSM(MOD_RSFT)

// ------- Define Aliases: Home Row Mods (HRMs) -------
#define HRW_LP    MT(MOD_LGUI, KC_A)
#define HRW_LR    MT(MOD_LALT, KC_S)
#define HRW_LM    MT(MOD_LCTL, KC_D)
#define HRW_LI    MT(MOD_LSFT, KC_F)
#define HRW_LME   MEH_T(KC_G)
#define HRW_RME   MEH_T(KC_H)
#define HRW_RI    MT(MOD_RSFT, KC_J)
#define HRW_RM    MT(MOD_RCTL, KC_K)
#define HRW_RR    MT(MOD_RALT, KC_L)
#define HRW_RP    MT(MOD_RGUI, KC_SCLN)

// ------- Define Aliases: Symbols -------
#define SM_EXCL   S(KC_1)     // !
#define SM_ADS    S(KC_2)     // @
#define SM_HASH   S(KC_3)     // #
#define SM_DLR    S(KC_4)     // $
#define SM_PERC   S(KC_5)     // %
#define SM_CRET   S(KC_6)     // ^
#define SM_AMPS   S(KC_7)     // &
#define SM_ASTR   S(KC_8)     // *
#define SM_LPRN   S(KC_9)     // (
#define SM_RPRN   S(KC_0)     // )
#define SM_LBRC   KC_LBRC     // [
#define SM_RBRC   KC_RBRC     // ]
#define SM_LCBR   S(KC_LBRC)  // {
#define SM_RCBR   S(KC_RBRC)  // }
#define SM_TICK   KC_GRV      // `
#define SM_TILD   S(KC_GRV)   // ~
#define SM_COMM   KC_COMM     // ,
#define SM_LT     S(KC_COMM)  // <
#define SM_DOT    KC_DOT      // .
#define SM_GT     S(KC_DOT)   // >
#define SM_SLSH   KC_SLSH     // /
#define SM_QUES   S(KC_SLSH)  // ?
#define SM_BSLS   KC_BSLS     // \ Backslash
#define SM_PIPE   S(KC_BSLS)  // |
#define SM_COLN   S(KC_SCLN)  // :
#define SM_SCLN   KC_SCLN     // ;
#define SM_DQT    S(KC_QUOT)  // "
#define SM_QUOT   KC_QUOT     // '
#define SM_EQL    KC_EQL      // =
#define SM_PLUS   S(KC_EQL)   // +
#define SM_MINS   KC_MINS     // -
#define SM_UNDS   S(KC_MINS)  // _

// ---------------------------------------------------------------
// Define Aliases: Editing
// ---------------------------------------------------------------
// TODO: add these next to AP_FFOX, and add os specific behavior for mac
#define _CUT      C(KC_X)
#define _COPY     C(KC_C)
#define _PASTE    C(KC_V)
#define _UNDO     C(KC_Z)
#define _FIND     C(KC_F)
// #define SEL_ALL  C(KC_A)

// ---------------------------------------------------------------
// Define Aliases: Community Modules
// ---------------------------------------------------------------
// ------- Getreuer's Select Word  -------
#define SEL_WRD SELECT_WORD
#define SEL_WRB SELECT_WORD_BACK
#define SEL_LNE SELECT_LINE
#define SEL_LNU SELECT_LINE_UP
#define SEL_ALL SELECT_ALL

// ---------------------------------------------------------------
// Define Aliases: For Opening AI chatbot
// ---------------------------------------------------------------
// Shortcut for firefox is needed for thr MC_GPT keycode
#define SCUT_FFOX  MEH(KC_1)  // Open Firefox Browser
#define URL_AI_CHATBOT "https://chat.openai.com/chat"

// ---------------------------------------------------------------
// Define Custom Keycodes (e.g., Macros, OS-specific Window Management, etc.)
// ---------------------------------------------------------------
enum custom_keycodes {
    // Macros
    MC_TICK = SAFE_RANGE,
    MC_GPT,   // Open ChatGPT in a browser (e.g., Firefox)

    // OS-specific window/application management
    WM_SWTCH,
    WM_CLOSE,
    WM_NEW,
    WM_TCLS,
    WM_MINIM,
    WM_MAXIM,
    WM_DESK,
    WM_SPOT,

    // File Management
    _RENAME,
    DEL_NORM,
    DEL_PERM,

    // Applications
    AP_FEXP,  // Open File Explorer
    AP_TERM,  // Open Terminal
    AP_FFOX,  // Open Firefox Browser
    AP_CHRM,  // Open Google Chrome Browser
    AP_SSHT,  // Open Screenshot Tool
    AP_EMOJ,  // Open Emoji Picker

    // Text Editing
    _HOME,
    _END,
    _REDO,

    // Mod-Tap Keys: MT_<HOLD><TAP>
    MT_TEMPLATE  // Tap: <Action_A>, Hold: <Action_B>

    // Tap Dance Keys: TD_<TAP_DANCE>
    /** TD_SFT,  // Tap: OSM(MOD_LSFT), Hold: KC_LSFT, Double Tap: KC_CAPS */

};

// Getreuer's Select Word module requires a OS Detection
// https://getreuer.info/posts/keyboards/select-word/index.html#mac-hotkeys
/** bool select_word_host_is_mac(void) { */
/**   return mod_config(MOD_LGUI) == MOD_LCTL;  // GUI/Ctrl swapped => Mac. */
/** } */

/** bool select_word_host_is_mac(void) { */
/**   // return true: MacOS, return false: Windows */
/**   return !is_windows_mode(); */
/** } */

// App Switcher State
static bool app_switch_active = false;
static uint16_t app_switch_timer = 0;
// How long after the last WM_SWTCH press before the app switcher
// is considered finished.
// NOTE: If a window is selected before this timeout, the app switcher will close immediately.
#define APP_SWITCH_TIMEOUT 800  // default: 100ms

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
// NOTE: The keycodes used inside this function, using tap_code16(kc), are treated literal even with CG_TOGG enabled.
// e.g., outside this func the CG_TOGG swapps C(KC_C) to G(KC_C), and vice versa, but it's not the case inside this func.
    switch (keycode) {

        // #######################################################
        // Windows Management
        // #######################################################
        // -------------------------------------------------------
        // App Switch
        // -------------------------------------------------------
        // FIXME: It was working before, but now we have a sticky Ctl (that needs keyboard disconnect to disable)
        case WM_SWTCH:
            if (record->event.pressed) {
                // First press: start the app switcher.
                if (!app_switch_active) {

                    app_switch_active = true;

                    if (is_windows_mode()) {
                        register_code(KC_LALT);
                    } else {
                        register_code(KC_LGUI);
                    }
                }

                // Every press of WM_SWTCH sends one Tab.
                tap_code(KC_TAB);

                // Restart the timeout after every press.
                app_switch_timer = timer_read();
            }

            return false;

        // -------------------------------------------------------
        // Close Window
        // -------------------------------------------------------
        case WM_CLOSE:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(A(KC_F4));
                } else {
                    tap_code16(G(KC_Q));
                }
            }
            return false;

        // -------------------------------------------------------
        // New Windows/Tab (Windows: Ctrl + N, macOS: Command + N)
        // -------------------------------------------------------
        case WM_NEW:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(C(KC_N));
                } else {
                    tap_code16(G(KC_N));
                }
            }
            return false;

        // -------------------------------------------------------
        // Close TAB/App Window (macOS: Command + W, Windows: Ctrl + W)
        // -------------------------------------------------------
        case WM_TCLS:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(C(KC_W));
                } else {
                    tap_code16(G(KC_W));
                }
            }
            return false;

        // -------------------------------------------------------
        // Minimize Window
        // -------------------------------------------------------
        case WM_MINIM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(G(KC_DOWN));
                } else {
                    tap_code16(G(KC_M));
                }
            }
            return false;


        // -------------------------------------------------------
        // Maximize Window
        // -------------------------------------------------------
        case WM_MAXIM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(G(KC_UP));
                } else {
                    tap_code16(A(G(KC_M)));
                }
            }
            return false;


        // -------------------------------------------------------
        // Show Desktop
        // -------------------------------------------------------
        case WM_DESK:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(G(KC_D));
                } else {
                    tap_code(KC_F11);
                }
            }
            return false;

        // -------------------------------------------------------
        // Spotlight Search (macOS: Command + Space, Windows: ALT + Space)
        // -------------------------------------------------------
        case WM_SPOT:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(A(KC_SPC));
                } else {
                    tap_code16(G(KC_SPC));
                }
            }
            return false;

        // #######################################################
        // File Management
        // #######################################################
        // -------------------------------------------------------
        // Rename File/Folder (Windows: F2, macOS: Enter)
        // -------------------------------------------------------
        case _RENAME:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(KC_F2);
                } else {
                    tap_code16(KC_ENT);
                }
            }
            return false;

        // -------------------------------------------------------
        // Normal Delete (Delete key on Windows, Backspace key on macOS)
        // -------------------------------------------------------
        case DEL_NORM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(KC_DEL);
                } else {
                    tap_code16(G(KC_BSPC));
                }
            }
            return false;

        // -------------------------------------------------------
        // Permanent Delete (Shift + Delete on Windows, Command + Delete on macOS)
        // -------------------------------------------------------
        case DEL_PERM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(S(KC_DEL));
                } else {
                    tap_code16(S(G(KC_BSPC)));
                }
            }
            return false;

        // #######################################################
        // Text Editing
        // #######################################################
        // -------------------------------------------------------
        // HOME (Windows: Home, macOS: Command + Left Arrow)
        // -------------------------------------------------------
        case _HOME:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(KC_HOME);
                } else {
                    tap_code16(G(KC_LEFT));
                }
            }
            return false;

        // -------------------------------------------------------
        // END (Windows: End, macOS: Command + Right Arrow)
        // -------------------------------------------------------
        case _END:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(KC_END);
                } else {
                    tap_code16(G(KC_RGHT));
                }
            }
            return false;

        // -------------------------------------------------------
        // REDO (Windows: Ctrl + Shift + Z (or, Ctrl + Y), macOS: Command + Shift + Z)
        // -------------------------------------------------------
        case _REDO:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(S(C(KC_Z)));
                    // tap_code16(C(KC_Y));
                } else {
                    tap_code16(S(G(KC_Z)));
                }
            }
            return false;

        // #######################################################
        // Applications
        // #######################################################

        // -------------------------------------------------------
        // File Explorer (Windows: Win + E, macOS: Command + Shift + G)
        // -------------------------------------------------------
        case AP_FEXP:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(G(KC_E));
                } else {
                    tap_code16(G(S(KC_G)));
                }
            }
            return false;

        // -------------------------------------------------------
        // Terminal (Windows: Ctrl+Alt+T, MacOS: ???)
        // -------------------------------------------------------
        case AP_TERM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(C(A(KC_T)));
                } else {
                    /** tap_code16(MEH(KC_3)); */
                    tap_code16(G(A(KC_T)));
                }
            }
            return false;

        // -------------------------------------------------------
        // Firefox Browser
        // -------------------------------------------------------
        case AP_FFOX:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(MEH(KC_1));
                } else {
                    tap_code16(MEH(KC_1));
                }
            }
            return false;

        // -------------------------------------------------------
        // Google Chrome Browser
        // -------------------------------------------------------
        case AP_CHRM:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(MEH(KC_2));
                } else {
                    tap_code16(MEH(KC_2));
                }
            }
            return false;

        // -------------------------------------------------------
        // Screenshot Tool
        // -------------------------------------------------------
        case AP_SSHT:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(S(G(KC_S)));
                } else {
                    tap_code16(S(G(KC_4)));
                }
            }
            return false;

        // -------------------------------------------------------
        // Screenshot Tool
        // -------------------------------------------------------
        case AP_EMOJ:
            if (record->event.pressed) {
                if (is_windows_mode()) {
                    tap_code16(G(KC_DOT));
                } else {
                    tap_code16(A(C(KC_SPC)));
                }
            }
            return false;

        // #######################################################
        // URLs/Websites
        // #######################################################
        // ------------------------------------------------------
        // Open AI chatbot in a browser (e.g., Firefox)
        // ------------------------------------------------------
        case MC_GPT:
            if (record->event.pressed) {
                // Launch Firefox using existing Firefox shortcut.
                tap_code16(AP_FFOX);
                // tap_code16(SCUT_FFOX);

                // Allow Firefox to start/focus.
                wait_ms(1200);

                // Focus address bar.
                tap_code16(C(KC_L));
                wait_ms(50);

                // Enter URL and navigate.
                SEND_STRING(URL_AI_CHATBOT);
                tap_code(KC_ENT);
            }
            return false;

        // #######################################################
        // Macros
        // #######################################################
        // -------------------------------------------------------
        // Output three backticks (```) for code blocks in Markdown or other formats.
        // -------------------------------------------------------
        case MC_TICK:
            if (record->event.pressed) {
                SEND_STRING("```");
            }
            return false;

        // #######################################################
        // Misc
        // #######################################################
        // -------------------------------------------------------
        // TAP-HOLD (Tap: <Action_A> | Hold: <Action_B>
        // -------------------------------------------------------
        /** case MT_TEMPLATE: */
        /**     static uint16_t MT_timer = 0;  // Timer variable to track key press duration */
        /**     if (record->event.pressed) { */
        /**         // Start the timer when the key is pressed. */
        /**         MT_timer = timer_read(); */
        /**     } else { */
        /**         // Calculate the elapsed time since the key was pressed. */
        /**         uint16_t elapsed_time = timer_elapsed(MT_timer); */
        /**  */
        /**         if (elapsed_time < 200) { */
        /**             // If the key was held for less than 200ms, treat it as a tap */
        /**             // Do Action A */
        /**         } else { */
        /**             // If held for 200ms or more, treat it as a hold */
        /**             // Do Action B */
        /**         } */
        /**     } */
        /**     return false; */

        // #######################################################
        // Tap Dance
        // #######################################################

    }
    return true;
}

// ########################################################################
// Matrix Scan Usert loging
// ########################################################################
/** This function gets called at every matrix scan, which is basically as often as the MCU can handle. */
/** Be careful what you put here, as it will get run a lot--even when user doesn't type. */
void matrix_scan_user(void) {
    // -------------------------------------------------------
    // Num Lock startup
    // -------------------------------------------------------
    if (numlock_pending &&
        timer_elapsed(numlock_timer) >= NUMLOCK_STARTUP_DELAY) {

        numlock_pending = false;

        if (!host_keyboard_led_state().num_lock) {
            tap_code(KC_NUM_LOCK);
        }
    }

    // -------------------------------------------------------
    // App Switcher (CMD+TAB) Timeout Handling
    // -------------------------------------------------------
    if (app_switch_active &&
        timer_elapsed(app_switch_timer) >= APP_SWITCH_TIMEOUT) {

        app_switch_active = false;

        if (is_windows_mode()) {
            unregister_code(KC_LALT);
        } else {
            unregister_code(KC_LGUI);
        }
    }
}

// ########################################################################
// Customize CAPS WORD behavior
// ########################################################################
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        /** case KC_MINS: */
            add_weak_mods(MOD_BIT(KC_LSFT));  // Apply shift to next key.
            return true;

        // Keycodes that continue Caps Word, without shifting.
        // Numbers
        case KC_1 ... KC_0:
        case KC_P1 ... KC_P0:
        // symbols on the base layer
        case KC_MINS:
        case KC_UNDS:
        // Text Editing keys
        case KC_BSPC:
        case KC_DEL:
            return true;

        default:
            return false;  // Deactivate Caps Word.
    }
}

// ######################################################
// Cutomize Tapping Term behavior
// ######################################################
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // Guide: longer tapping terms (ms) means: a key must be held longer to be registered as a hold, and vice versa.
        // If you want to avoid accidental hold, set a longer tapping term.
        // If you want to avoid accidental tap, set a shorter tapping term.
        // A caveat: Set high tapping terms leads to delays, as the keyboard has to wait longer to determine if a key is a tap or a hold.
        // A caveat: the optimal tapping terms depends on switch type (linear or tactile) and/or actuation force (42g vs 35g).

        // ------------------------------------------------------
        // Thumb keys, i.e., LT, MO, etc.
        // ------------------------------------------------------
        // As we use these layers for numbers, symbols, navigation, etc., it's better to make taps more deliberate by setting a smaller tapping term.
        // Moreover, Tap keys such as ENT, ESC or SPACE are dangerous to accidentally trigger when typing fast, hence a smaller tapping term.

        /** General thumb keys */
        /** These keys are mostly used for tapping, as their layer is not used while typing fast, hence a longer tapping term (i.e., tap-preferred) */
        case LT_NUM:
        case LT_FN:
            return THUMB_TAP_TERM;

        /** The thumb key with Space as tap*/
        // Set a shorter tapping term for SPC to avoid accidental ENT taps when typing fast or accidentally resting finger on the key.
        // NOTE: [ME] By adding thumb keys to PERSMIISIVE_HOLD or HOLD_ON_OTHER_KEY_PRESS, there is less need to lowe tap_term to avoid accidental tap.
        // However, it's still good practice as it reinforces the habit of more intentional tap press--as a lower tap_term calls for faster tap-and-release of the key.
        // TODO: use `switch (get_tap_keycode(keycode))` for SPC, ENT, ESC, etc., to make it more robust, as the tap keycode might be changed in the future.
        case LT_NAV:
            return SPACE_TAP_TERM;

        /** The thumb key with Enter as tap*/
        // Set a shorter tapping term for ENT to avoid accidental ENT taps when typing fast or accidentally resting finger on the key.
        // TODO: use `switch (get_tap_keycode(keycode))` for SPC, ENT, ESC, etc., to make it more robust, as the tap keycode might be changed in the future.
        case LT_SYM:
            return ENTER_TAP_TERM;

        // ------------------------------------------------------
        // Home Row Mod (HRM) keys, i.e., MT
        // ------------------------------------------------------
        // Index Finger HRMs
        case HRW_LI:
        case HRW_RI:
            return INDEX_TAP_TERM;
        // MEH HRMs (using Index Finger but slower to reach)
        case HRW_LME:
        case HRW_RME:
            return MEH_TAP_TERM;
        // Middle Finger HRMs
        case HRW_LM:
        case HRW_RM:
            return MIDDY_TAP_TERM;
        // Ring Finger HRMs
        case HRW_LR:
        case HRW_RR:
            return RINGY_TAP_TERM;
        // Pinky Finger HRMs
        case HRW_LP:
        case HRW_RP:
            return PINKY_TAP_TERM;

        // ------------------------------------------------------
        // Standard keys
        // ------------------------------------------------------
        // NOTE: It's recommended to use tap-mod/tap-layer keys instead of the standard keys.
        /** case KC_SPC: */
        /**     return TAPPING_TERM - 50; */

        // ------------------------------------------------------
        // The default behavior when the keycode is not covered by the above cases.
        // ------------------------------------------------------
        default:
            return TAPPING_TERM; // Uses the default value in config.h
    }
}

// ######################################################
// Customizing the Flow Tap behavior
// ######################################################

// ------------------------------------------------------
// Define which keys are considered flow-tap keys.
// ------------------------------------------------------
// NOTE: If you define both is_flow_tap_key() and get_flow_tap_term(), then the latter takes precedence.
// NOTE: All the MT and LT keys which have an alphanum key as their tap are enabled by default, including HRM keys, hence no need to override.

bool is_flow_tap_key(uint16_t keycode) {

    // Disable Flow Tap on hotkeys (i.e., when Control or Alt is pressed), to avoid accidental taps when typing fast.
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false;
    }

    switch (get_tap_keycode(keycode)) {
        // ------------------------------------------------------
        // Add the char keys in the base layer as Flow Tap keys, to avoid accidental holds when typing fast.
        // ------------------------------------------------------
        // NOTE: This already covers the HRM keys as well, as they are MT keys with alphanum tap keys.

        // NOTE: As the NAV layer is used for numbers, typing numbers when fast typing is hard with Space as Flow Tap
        // which results in accidental Space+1st_row_chars instead of numbers.
        // case KC_SPC:  // Comment if want to Disable Flow Tap for Space key.
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
            return true;
    }
    // The Flow Tap is disabled by default for all other keys.
    return false;
}

// ------------------------------------------------------
// Set diff FLOW_TAP_TERM for different keys, to avoid accidental taps when typing fast.
// ------------------------------------------------------
// NOTE: If you define both is_flow_tap_key() and get_flow_tap_term(), then the latter takes precedence.

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record,
                           uint16_t prev_keycode) {
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        switch (keycode) {
            // NOTE: Be sure not to include the keys that were not enabled in `is_flow_tap_key()` to avoid conflicts.
            // by `return 0`, we can disable FLOW_TAP_TERM for any specified keys, However it's recommended to use `is_flow_tap_key()` to disable Flow Tap.

            // ------------------------------------------------------
            // Home Row Mod (HRM) keys, i.e., MT
            // ------------------------------------------------------
            // Index Finger HRMs
            case HRW_LI:
            case HRW_RI:
                return INDEX_FLOW_TAP_TERM;
            // MEH HRMs (using Index Finger but slower to reach)
            case HRW_LME:
            case HRW_RME:
                return MEH_FLOW_TAP_TERM;
            // Middle Finger HRMs
            case HRW_LM:
            case HRW_RM:
                return MIDDY_FLOW_TAP_TERM;
            // Ring Finger HRMs
            case HRW_LR:
            case HRW_RR:
                return RINGY_FLOW_TAP_TERM;
            // Pinky Finger HRMs
            case HRW_LP:
            case HRW_RP:
                return PINKY_FLOW_TAP_TERM;

            // The default behavior is to use FLOW_TAP_TERM iff both the current and previous keycodes are flow-tap keys.
            default:
              return FLOW_TAP_TERM;  // Longer timeout otherwise.
        }
    }

    // by returning zero/0, we disable FLOW_TAP_TERM for all other keys (i.e., non-flow-tap keys).
    return 0;  // Disable Flow Tap.
}

// ######################################################
// Customizing the Quick Tap behavior
// ######################################################
// WARN: QUICK_TAP_TERM timing will also impact anything that uses tapping toggles (Such as the TT layer keycode, and the One Shot Tap Toggle).

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // ------------------------------------------------------
        // Home Row Mod (HRM) keys, i.e., MT
        // ------------------------------------------------------
        // Index Finger HRMs
        case HRW_LI:
        case HRW_RI:
            return INDEX_QUICK_TAP_TERM;
        // MEH HRMs (using Index Finger but slower to reach)
        case HRW_LME:
        case HRW_RME:
            return MEH_QUICK_TAP_TERM;
        // Middle Finger HRMs
        case HRW_LM:
        case HRW_RM:
            return MIDDY_QUICK_TAP_TERM;
        // Ring Finger HRMs
        case HRW_LR:
        case HRW_RR:
            return RINGY_QUICK_TAP_TERM;
        // Pinky Finger HRMs
        case HRW_LP:
        case HRW_RP:
            return PINKY_QUICK_TAP_TERM;

        default:
            return QUICK_TAP_TERM;
    }
}

// ######################################################
// Customizing PERMISSIVE_HOLD behavior (~ZMK's "balanaced" flavor)
// ######################################################
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // return true: the PERMISSIVE_HOLD is activated, and vice versa.
        // NOTE: Don't enable both HOLD_ON_OTHER_KEY_PRESS and PERMISSIVE_HOLD for the same key, as it will cause conflicts.

        // Add thumb cluster keys as permissive_hold keys
        case LT_NUM:
        case LT_CSR:
        case LT_NAV:
        case LT_SYM:
        case LT_FN:
        case LT_MSE:
            // Immediately select the hold action when another key is tapped.
            return true;

        default:
            // Do not select the hold action when another key is tapped.
            return false;
    }
}

// ######################################################
// Customizing HOLD_ON_OTHER_KEY_PRESS behavior (~ZMK's "prefer-hold" flavor)
// ######################################################
// It's similar to ZMK's "hold-preferred" flavor.
// bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
//     switch (keycode) {
//         // return true: the HOLD_ON_OTHER_KEY_PRESS is activated, and vice versa.
//         // NOTE: Don't enable both HOLD_ON_OTHER_KEY_PRESS and PERMISSIVE_HOLD for the same key, as it will cause conflicts.

//         // Immediately select the hold action when another key is pressed.
//         case LT_NUM:
//         case LT_CSR:
//         case LT_NAV:
//         case LT_SYM:
//         case LT_FN:
//         case LT_MSE:
//             return true;

//         // Do not select the hold action when another key is pressed.
//         default:
//             return false;
//     }
// }

// ######################################################
// Keymap Layout Configuration
// ######################################################
// clang-format off

// Clear keymap template:
/**
    [<Layer_Name>] = LAYOUT_split_3x6_3_ex2(
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,                      _______,  _______,  _______,  _______,  _______,  _______,
                                      _______,  _______,  _______,                      _______,  _______,  _______
    ),
*/

/**
    [_FACTORY] = LAYOUT_split_3x6_3_ex2(
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     XXXXXXX,  XXXXXXX,  KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_BSLS,
        KC_ESC,   KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     XXXXXXX,  XXXXXXX,  KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                         KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,
                                      KC_DEL,   KC_BSPC,  KC_SPC,                       KC_ENT,   KC_INS,   KC_PRT
    ),
*/

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[_QWERTY_3R] = LAYOUT_split_3x6_3_ex2(
    KC_LBRC,  KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     XXXXXXX,  XXXXXXX,  KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_RBRC,
    KC_BSPC,  HRW_LP,   HRW_LR,   HRW_LM,   HRW_LI,   HRW_LME,  MO_MGC,   MO_MGC,   HRW_RME,  HRW_RI,   HRW_RM,   HRW_RR,   HRW_RP,   KC_QUOT,
    ST_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                         KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  ST_RSFT,
                                  MO_CSR,   LT_NUM,   LT_NAV,                       LT_SYM,   LT_FN,    MO_MSE
),

/** [_BASE_STD] = LAYOUT_split_3x6_3_ex2( */
/**     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     XXXXXXX,  XXXXXXX,  KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_BSLS, */
/**     KC_ESC,   KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     MO_MGC,   MO_MGC,   KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT, */
/**     KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,                         KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT, */
/**                                   KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,   KC_RALT,  MO_FN */
/** ), */

[_TYPING] = LAYOUT_split_3x6_3_ex2(
    _______,  _______,  _______,  _______,  _______,  _______,  XXXXXXX,  XXXXXXX,  _______,  _______,  _______,  _______,  _______,  _______,
    _______,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     _______,  _______,  KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  _______,
    _______,  _______,  _______,  _______,  _______,  _______,                      _______,  _______,  _______,  _______,  _______,  _______,
                                  _______,  _______,  _______,                      _______,  _______,  _______
),

[_GAMING] = LAYOUT_split_3x6_3_ex2(
    KC_M,     KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     XXXXXXX,  XXXXXXX,  _______,  _______,  KC_UP,    _______,  _______,  _______,
    KC_I,     KC_LSFT,  KC_A,     KC_S,     KC_D,     KC_F,     _______,  _______,  _______,  KC_LEFT,  KC_DOWN,  KC_RGHT,  _______,  _______,
    KC_G,     KC_LCTL,  KC_Z,     KC_X,     KC_C,     KC_V,                         _______,  _______,  _______,  _______,  _______,  _______,
                                  XXXXXXX,  XXXXXXX,  KC_SPC,                       KC_ENT,   KC_ESC,   XXXXXXX
),

[_SYMBOL] = LAYOUT_split_3x6_3_ex2(
    SM_EXCL,  KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     XXXXXXX,  XXXXXXX,  KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     XXXXXXX,
    SM_HASH,  SM_CRET,  SM_EQL,   SM_UNDS,  SM_DLR,   SM_ASTR,  _______,  _______,  XXXXXXX,  KC_RSFT,  KC_RCTL,  KC_RALT,  KC_RGUI,  MC_TICK,
    SM_AMPS,  SM_LT,    SM_PIPE,  SM_MINS,  SM_GT,    SM_PLUS,                      KC_TAB,   KC_SPC,   KC_ENT,   KC_BSPC,  KC_DEL,   XXXXXXX,
                                  _______,  SM_PERC,  SM_ADS,                       _______,  _______,  _______
),

[_NAVIGATE] = LAYOUT_split_3x6_3_ex2(
    XXXXXXX,  KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     XXXXXXX,  XXXXXXX,  KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     XXXXXXX,
    DEL_NORM, KC_LGUI,  KC_LALT,  KC_LCTL,  KC_LSFT,  SEL_WRD,  _______,  _______,  _HOME,    KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT,  _END,
    XXXXXXX,  _UNDO,    _CUT,     _COPY,   _PASTE,    SEL_LNE,                      SM_LBRC,  SM_LCBR,  SM_LPRN,  SM_RPRN,  SM_RCBR,  SM_RBRC,
                                  _______,  _______,  _______,                      SM_BSLS,  SM_TICK,  _______
),

[_NUMBER] = LAYOUT_split_3x6_3_ex2(
    XXXXXXX,  KC_DEL,   KC_BSPC,  KC_ENT,   KC_SPC,   KC_TAB,    XXXXXXX,  XXXXXXX,  KC_NUM,   KC_P7,   KC_P8,    KC_P9,    SM_COLN,  SM_PERC,
    KC_CALC,  KC_LGUI,  KC_LALT,  KC_LCTL,  KC_LSFT,  SEL_WRD,   _______,  _______,  SM_LPRN,  KC_P4,   KC_P5,    KC_P6,    KC_PMNS,  KC_PPLS,
    XXXXXXX,  _UNDO,    _CUT,     _COPY,    _PASTE,   SEL_LNE,                       SM_RPRN,  KC_P1,   KC_P2,    KC_P3,    KC_PAST,  KC_PSLS,
                                  _______,  _______,  _______,                       KC_P0,    KC_PDOT, XXXXXXX
),

[_CURSOR] = LAYOUT_split_3x6_3_ex2(
    KC_ESC,   WM_CLOSE, WM_TCLS,  AP_FEXP,  _RENAME,  WM_NEW,   XXXXXXX,  XXXXXXX,  _______,  _______,  _______,  _______,  _______,  _______,
    DEL_NORM, KC_LGUI,  KC_LALT,  KC_LCTL,  KC_LSFT,  _FIND,    _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
    KC_ENT,   _UNDO,    _CUT,     _COPY,    _PASTE,   _______,                      _______,  _______,  _______,  _______,  _______,  _______,
                                  _______,  KC_TAB,   KC_SPC,                       _______,  _______,  _______
),

[_MOUSE] = LAYOUT_split_3x6_3_ex2(
    XXXXXXX,  XXXXXXX,  MS_BTN4,  MS_WHLU,  MS_BTN5,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  MS_BTN4,  MS_UP,    MS_BTN5,  XXXXXXX,  XXXXXXX,
    KC_APP,   KC_LCTL,  MS_WHLL,  MS_WHLD,  MS_WHLR,  XXXXXXX,  _______,  _______,  MS_WHLU,  MS_LEFT,  MS_DOWN,  MS_RGHT,  KC_LCTL,  KC_APP,
    XXXXXXX,  _UNDO,    _CUT,     _COPY,    _PASTE,   XXXXXXX,                      MS_WHLD,  MS_BTN1,  MS_BTN3,  MS_BTN2,  XXXXXXX,  XXXXXXX,
                                  MS_BTN3,  MS_BTN1,  MS_BTN2,                      _______,  _______,  _______
),

[_FUNCTION] = LAYOUT_split_3x6_3_ex2(
    KC_INS,   KC_MUTE,  KC_VOLD,  KC_VOLU,  XXXXXXX,  AP_TERM,  XXXXXXX,  XXXXXXX,  AP_SSHT,  KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F13,
    KC_CAPS,  KC_LGUI,  KC_LALT,  KC_LCTL,  KC_LSFT,  AP_CHRM,  _______,  _______,  AP_EMOJ,  KC_F4,    KC_F5,    KC_F6,    KC_F11,   KC_F14,
    TG_TYP,   KC_MPLY,  KC_MPRV,  KC_MNXT,  MC_GPT,   AP_FFOX,                      AP_FEXP,  KC_F1,    KC_F2,    KC_F3,    KC_F12,   KC_F15,
                                  _______,  _______,  _______,                      _______,  _______,  _______
),

[_MAGIC] = LAYOUT_split_3x6_3_ex2(
    UG_TOGG,  BT_PRF1,  BT_PRF2,  BT_PRF3,  OU_2P4G,  OU_USB,   XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
    QK_BOOT,  UG_HUEU,  UG_VALU,  UG_SATU,  XXXXXXX,  TG_GAME,  _______,  _______,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  QK_BOOT,
    XXXXXXX,  UG_HUED,  UG_VALD,  UG_SATD,  XXXXXXX,  XXXXXXX,                      XXXXXXX,  CG_TOGG,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
                                  TG_CSR,   TG_NUM,   TG_NAV,                       TG_SYM,   TG_FN,    TG_MSE
),

};

// Define the encoder rotation map for each layer
#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_QWERTY_3R]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_TYPING]      = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    /** [_BASE_STD]    = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), }, */
    [_FUNCTION]    = { ENCODER_CCW_CW(UG_VALD, UG_VALU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_MAGIC]       = { ENCODER_CCW_CW(UG_VALD, UG_VALU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_SYMBOL]      = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_NUMBER]      = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_CURSOR]      = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
    [_GAMING]      = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_RGHT, KC_LEFT), },
};
#endif // ENCODER_MAP_ENABLE

// ------- RGB Light Configuration -------

// Corne v4.1 RGB LED Index Map
// NOTE: For split keyboards, the layout becomes vertical and indices jump between halves.
// https://docs.qmk.fm/features/split_keyboard#layout-macro
/**
                  KEY INDEX MAP

    00 01 02 03 04 05 06    07 08 09 10 11 12 13
    14 15 16 17 18 19 20    21 22 23 24 25 26 27
    28 29 30 31 32 33          34 35 36 37 38 39
             40 41 42          43 44 45
------------------------------------------------------------
                  LED INDEX MAP

    18 17 12 11 04 03 21    44 26 27 34 35 40 41
    19 16 13 10 05 02 22    45 25 28 33 36 39 42
    20 15 14 09 06 01          24 29 32 37 38 43
             08 07 00          23 30 31

*/

// Set RGB color for an array of LED indices.
static void set_rgb_color(
    const uint8_t *rgb_index,
    uint8_t rgb_index_size,
    rgb_t rgb_color
) {
    for (uint8_t i = 0; i < rgb_index_size; i++) {
        rgb_matrix_set_color(
            rgb_index[i],
            rgb_color.r,
            rgb_color.g,
            rgb_color.b
        );
    }
}

#define SET_RGB_COLOR(rgb_index, rgb_color) \
    set_rgb_color(rgb_index, ARRAY_SIZE(rgb_index), rgb_color)


// Change RGB Color per Layer
bool rgb_matrix_indicators_user(void) {
    /** Current RGB brightness--to be used alongside colors, so the brightness follows that of keyboard. */
    uint8_t val = rgb_matrix_get_val();

    // ---------------------------------------------------------------
    // Define Aliases: Colors
    // ---------------------------------------------------------------

    /** Black/Off */
    hsv_t hsv_off = (hsv_t){0, 0, 0};
    rgb_t rgb_off = hsv_to_rgb(hsv_off);

    /** hsv_t hsv_grey = (hsv_t){0, 0, val / 2}; */
    /** rgb_t rgb_grey = hsv_to_rgb(hsv_grey); */

    hsv_t hsv_white = (hsv_t){0, 0, val};
    rgb_t rgb_white = hsv_to_rgb(hsv_white);

    hsv_t hsv_white_warm = (hsv_t){25, 200, val};
    rgb_t rgb_white_warm = hsv_to_rgb(hsv_white_warm);

    hsv_t hsv_red = (hsv_t){0, 255, val};
    rgb_t rgb_red = hsv_to_rgb(hsv_red);

    /** hsv_t hsv_pink = (hsv_t){0, 220, val};  // Pink (Pale) */
    hsv_t hsv_pink = (hsv_t){245, 255, val};  // Pink (Deep): Rose
    rgb_t rgb_pink = hsv_to_rgb(hsv_pink);

    hsv_t hsv_green = (hsv_t){85, 255, val};
    rgb_t rgb_green = hsv_to_rgb(hsv_green);

    hsv_t hsv_lime = (hsv_t){64, 200, val};
    rgb_t rgb_lime = hsv_to_rgb(hsv_lime);

    hsv_t hsv_blue = (hsv_t){170, 255, val};
    rgb_t rgb_blue = hsv_to_rgb(hsv_blue);

    /** hsv_t hsv_cyan = (hsv_t){150, 255, val}; */
    hsv_t hsv_cyan = (hsv_t){127, 255, val};
    rgb_t rgb_cyan = hsv_to_rgb(hsv_cyan);

    hsv_t hsv_orange = (hsv_t){20, 255, val};
    rgb_t rgb_orange = hsv_to_rgb(hsv_orange);

    /** hsv_t hsv_yellow = (hsv_t){43, 255, val}; */
    /** rgb_t rgb_yellow = hsv_to_rgb(hsv_yellow); */

    hsv_t hsv_purple = (hsv_t){191, 255, val};
    rgb_t rgb_purple = hsv_to_rgb(hsv_purple);

    /** Home Row Mods (HRMs) Color */
    rgb_t rgb_hrm = hsv_to_rgb(hsv_blue);

    // ---------------------------------------------------------------
    // Setup RGB Lighting per Layer
    // ---------------------------------------------------------------
    /** Turn off all RGB LEDs first. */
    rgb_matrix_set_color_all(rgb_off.r, rgb_off.g, rgb_off.b);

    /** Get the highest active layer. */
    uint8_t active_layer = get_highest_layer(layer_state | default_layer_state);

    // ---------------------------------------------------------------
    // Layer-Specific RGB Lighting
    // ---------------------------------------------------------------
    switch (active_layer) {

        // ---------------------------------------------------------------
        // BASE STANDARD
        // ---------------------------------------------------------------
        /** case _BASE_STD: { */
        /**     rgb_matrix_set_color_all( */
        /**         rgb_pink.r, */
        /**         rgb_pink.g, */
        /**         rgb_pink.b */
        /**     ); */
        /**  */
        /**     break; */
        /** } */

        // ---------------------------------------------------------------
        // BASE SPLIT / TYPING
        // ---------------------------------------------------------------
        case _QWERTY_3R:
        case _TYPING: {
            static const uint8_t base_spl_rgb_idx[] = {
                18, 17, 12, 11, 4, 3, 21,     44, 26, 27, 34, 35, 40, 41,
                19, 16, 13, 10, 5, 2, 22,     45, 25, 28, 33, 36, 39, 42,
                20, 15, 14,  9, 6, 1,             24, 29, 32, 37, 38, 43,
                         8,  7, 0,                23, 30, 31
            };

            SET_RGB_COLOR(base_spl_rgb_idx, rgb_white_warm);

            /** Set diff color for HRMs only on _QWERTY_3R. */
            if (active_layer == _QWERTY_3R) {
                static const uint8_t hrm_rgb_idx[] = {
                    16, 13, 10, 5,  // Left HRMs
                    28, 33, 36, 39   // Right HRMs
                };
                SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);
            }

            break;
        }

        // ---------------------------------------------------------------
        // NUMBER
        // ---------------------------------------------------------------
        case _NUMBER: {
            /** 3x3 keypad + 0: */
            static const uint8_t rgb_idx_number[] = {
                27, 34, 35,
                28, 33, 36,
                29, 32, 37,
                23, 30
            };
            SET_RGB_COLOR(rgb_idx_number, rgb_green);

            /** Set diff color for HRMs */
            static const uint8_t hrm_rgb_idx[] = {
                16, 13, 10, 5  // Left HRMs
            };
            SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);

            /** if Numlock in ON, Turn its key on */
            if (host_keyboard_led_state().num_lock) {
                rgb_matrix_set_color(26, rgb_red.r, rgb_red.g, rgb_red.b);
            }

            break;
        }

        // ---------------------------------------------------------------
        // FUNCTION
        // ---------------------------------------------------------------
        case _FUNCTION: {
            /** F1-F12: */
            static const uint8_t rgb_idx_funcs[] = {
                27, 34, 35, 38,
                28, 33, 36, 39,
                29, 32, 37, 40
            };
            SET_RGB_COLOR(rgb_idx_funcs, rgb_orange);

            /** Set diff color for HRMs */
            static const uint8_t hrm_rgb_idx[] = {
                16, 13, 10, 5  // Left HRMs
            };
            SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);

            /** Set diff color for Volume and Media control */
            /** VOLDN/MPRV */
            rgb_matrix_set_color(17, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            rgb_matrix_set_color(15, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** MUTE/MPLY */
            rgb_matrix_set_color(12, rgb_red.r, rgb_red.g, rgb_red.b);
            rgb_matrix_set_color(14, rgb_red.r, rgb_red.g, rgb_red.b);
            /** VOLUP/MNXT */
            rgb_matrix_set_color(11, rgb_green.r, rgb_green.g, rgb_green.b);
            rgb_matrix_set_color(9, rgb_green.r, rgb_green.g, rgb_green.b);

            break;
        }

        // ---------------------------------------------------------------
        // MAGIC
        // ---------------------------------------------------------------
        case _MAGIC: {
            /** Bluetooth */
            static const uint8_t rgb_idx_bluetooth[] = {
                17, 12, 11
            };
            SET_RGB_COLOR(rgb_idx_bluetooth, rgb_blue);

            /** Wireless 2.4 G */
            rgb_matrix_set_color(4, rgb_green.r, rgb_green.g, rgb_green.b);

            /** RGB Toggle */
            rgb_matrix_set_color(18, rgb_purple.r, rgb_purple.g, rgb_purple.b);

            /** RGB Brightness/Saturation/Hue */
            static const uint8_t rgb_idx_rgb_ctrl_increase[] = {
                16, 13, 10
            };

            static const uint8_t rgb_idx_rgb_ctrl_decrease[] = {
                15, 14, 9
            };
            SET_RGB_COLOR(rgb_idx_rgb_ctrl_increase, rgb_green);
            SET_RGB_COLOR(rgb_idx_rgb_ctrl_decrease, rgb_orange);

            /** Bootloader */
            static const uint8_t rgb_idx_bootloader[] = {
                19, 42
            };
            SET_RGB_COLOR(rgb_idx_bootloader, rgb_red);

            /** Mac/Win Toggle (CG_TOGG) */
            rgb_matrix_set_color(29, rgb_blue.r, rgb_blue.g, rgb_blue.b);

            /** Gaming Mode Toggle (TG_GAME) */
            rgb_matrix_set_color(2, rgb_red.r, rgb_red.g, rgb_red.b);

            break;
        }

        // ---------------------------------------------------------------
        // NAVIGATE
        // ---------------------------------------------------------------
        case _NAVIGATE: {
            static const uint8_t rgb_idx_nav[] = {
                28, 33, 36, 39      // Arow keys (jkl;)
            };
            SET_RGB_COLOR(rgb_idx_nav, rgb_purple);

            /** Set diff color for HRMs */
            static const uint8_t hrm_rgb_idx[] = {
                16, 13, 10, 5  // Left HRMs
            };
            SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);

            /** Symbol-Groups keys LED Colors  **/
            static const uint8_t led_idx_sym_groups[] = {
                24, 29, 32, 37, 38, 43
            };
            SET_RGB_COLOR(led_idx_sym_groups, rgb_cyan);

            // Set color for the number row
            static const uint8_t rgb_idx_num_row[] = {
                17, 12, 11, 4, 3,     26, 27, 34, 35, 40
            };
            SET_RGB_COLOR(rgb_idx_num_row, rgb_white_warm);

            /** Set diff color for CUT/COPY/PASTE/UNDO */
            /** UNDO */
            rgb_matrix_set_color(15, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** CUT */
            rgb_matrix_set_color(14, rgb_red.r, rgb_red.g, rgb_red.b);
            /** COPY */
            rgb_matrix_set_color(9, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** PASTE */
            rgb_matrix_set_color(6, rgb_green.r, rgb_green.g, rgb_green.b);

            // Set color for DEL
            rgb_matrix_set_color(19, rgb_red.r, rgb_red.g, rgb_red.b);

            // Set color for Getreuer's Select_WORD keys (SEL_ALL, SEL_WRD, SEL_LNE, _FIND)
            static const uint8_t rgb_idx_gesture[] = {
                1, 2
            };
            SET_RGB_COLOR(rgb_idx_gesture, rgb_lime);

            break;
        }

        // ---------------------------------------------------------------
        // CURSOR
        // ---------------------------------------------------------------
        case _CURSOR: {
            /** Set diff color for HRMs */
            static const uint8_t hrm_rgb_idx[] = {
                16, 13, 10, 5  // Left HRMs
            };
            SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);

            /** Set diff color for CUT/COPY/PASTE/UNDO */
            /** UNDO */
            rgb_matrix_set_color(15, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** CUT */
            rgb_matrix_set_color(14, rgb_red.r, rgb_red.g, rgb_red.b);
            /** COPY */
            rgb_matrix_set_color(9, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** PASTE */
            rgb_matrix_set_color(6, rgb_green.r, rgb_green.g, rgb_green.b);

            // Set color for DEL
            rgb_matrix_set_color(19, rgb_red.r, rgb_red.g, rgb_red.b);

            break;
        }

        // ---------------------------------------------------------------
        // MOUSE
        // ---------------------------------------------------------------
        case _MOUSE: {
            static const uint8_t rgb_idx_nav[] = {
                    34,
                28, 33, 36
            };
            SET_RGB_COLOR(rgb_idx_nav, rgb_purple);

            static const uint8_t rgb_idx_scroll[] = {
                    11,
                13, 10, 5
            };
            SET_RGB_COLOR(rgb_idx_scroll, rgb_blue);

            static const uint8_t rgb_idx_clicks[] = {
                29, 32, 37,      // Left, Middle and Right Mouse Buttons
                7, 0
            };
            SET_RGB_COLOR(rgb_idx_clicks, rgb_orange);

            /** Set diff color for CUT/COPY/PASTE/UNDO */
            /** UNDO */
            /** rgb_matrix_set_color(15, rgb_orange.r, rgb_orange.g, rgb_orange.b); */
            /** CUT */
            rgb_matrix_set_color(14, rgb_red.r, rgb_red.g, rgb_red.b);
            /** COPY */
            rgb_matrix_set_color(9, rgb_orange.r, rgb_orange.g, rgb_orange.b);
            /** PASTE */
            rgb_matrix_set_color(6, rgb_green.r, rgb_green.g, rgb_green.b);

            break;
        }
        // ---------------------------------------------------------------
        // Gaming
        // ---------------------------------------------------------------
        case _GAMING:
        {
            /** Left, Down, Up, Right. */
            static const uint8_t rgb_idx_gaming[] = {
                    11,        //   W
                13, 10, 5,     // A S D

                    34,        //      Up
                28, 33, 36     // Left Down Right

            };
            SET_RGB_COLOR(rgb_idx_gaming, rgb_red);

            break;
        }

        // ---------------------------------------------------------------
        // SYMBOL
        // ---------------------------------------------------------------
        case _SYMBOL: {
            /** ALL Symbol Kyes LED Color */

            // Use Sunsau's red (quotes), green (arrows), blue (groups), purple (flips), and yellow (Vim) colors for symbols
            /** Quotes keys LED Colors  **/
            static const uint8_t led_idx_sym_quotes[] = {
            };
            SET_RGB_COLOR(led_idx_sym_quotes, rgb_pink);

            /** Symbol-Arrows keys LED Colors  **/
            static const uint8_t led_idx_sym_arrows[] = {
                    13,
                15, 14, 9, 6
            };
            SET_RGB_COLOR(led_idx_sym_arrows, rgb_green);

            /** Symbol-Flips keys LED Colors  **/
            static const uint8_t led_idx_sym_flips[] = {
                18
            };
            SET_RGB_COLOR(led_idx_sym_flips, rgb_purple);

            /** Symbol-VIM keys LED Colors  **/
            static const uint8_t led_idx_sym_vim[] = {
                19, 16, 5, 2,
                0, 7
            };
            SET_RGB_COLOR(led_idx_sym_vim, rgb_orange);

            /** Symbol-Misc keys LED Colors  **/
            static const uint8_t led_idx_sym_misc[] = {
            };
            SET_RGB_COLOR(led_idx_sym_misc, rgb_white);

            /** Set diff color for HRMs */
            static const uint8_t hrm_rgb_idx[] = {
                28, 33, 36, 39   // Right HRMs
            };
            SET_RGB_COLOR(hrm_rgb_idx, rgb_hrm);

            // Set color for the number row
            static const uint8_t rgb_idx_num_row[] = {
                17, 12, 11, 4, 3,     26, 27, 34, 35, 40
            };
            SET_RGB_COLOR(rgb_idx_num_row, rgb_white_warm);

            break;
        }

        // ---------------------------------------------------------------
        // DEFAULT
        // ---------------------------------------------------------------
        default: {
            rgb_matrix_set_color_all(
                rgb_pink.r,
                rgb_pink.g,
                rgb_pink.b
            );

            break;
        }
    }

    // ---------------------------------------------------------------
    // CTRL/GUI SWAP INDICATOR
    // ---------------------------------------------------------------
    /** Change the color of  a specific key, whenever CG_TOGG is active. */
    if (keymap_config.swap_lctl_lgui) {
        /** LED 80 is the LALT/LCMD key. */
        rgb_matrix_set_color(8, rgb_blue.r, rgb_blue.g, rgb_blue.b);
        rgb_matrix_set_color(31, rgb_blue.r, rgb_blue.g, rgb_blue.b);
    }

    // ---------------------------------------------------------------
    // CAPS LOCK INDICATOR
    // ---------------------------------------------------------------
    /** Change the Color of a specific key, when CAPS LOCK is active */
    if (host_keyboard_led_state().caps_lock) {
        rgb_matrix_set_color(19, rgb_red.r, rgb_red.g, rgb_red.b);
    }

    // ---------------------------------------------------------------
    // CAPS WORD INDICATOR
    // ---------------------------------------------------------------
    if (is_caps_word_on()) {
        // Single LED indicator
        /** rgb_matrix_set_color(20, rgb_red.r, rgb_red.g, rgb_red.b); */
        // Multiple LED indicator
        static const uint8_t led_idx_caps_word[] = {
                18, 17, 12, 11, 4, 3,     26, 27, 34, 35, 38, 43,
                19, 16, 13, 10, 5, 2,     25, 28, 33, 36, 39, 42,
                20, 15, 14,  9, 6, 1,     24, 29, 32, 37, 40, 41,
        };
        SET_RGB_COLOR(led_idx_caps_word, rgb_red);
        // Whole Keyboard indicator
        /** rgb_matrix_set_color_all(rgb_red.r, rgb_red.g, rgb_red.b); */
    }

    return false;
}

