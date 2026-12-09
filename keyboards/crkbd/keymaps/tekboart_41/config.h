#pragma once

// ########################################################################
// Tap-Hold Configs
// ########################################################################

// ------------------------------------------------------------------------
// General tapping TERMs
// ------------------------------------------------------------------------
// Sunsaku's suggested TAPPING_TERM, based on difficulty:
// LEVEL 0 => sunaku (150ms)
// LEVEL 1 => novice (500ms)
// LEVEL 2 => slower (400ms)
// LEVEL 3 => normal (300ms)
// LEVEL 4 => faster (200ms)
// LEVEL 5 => expert (100ms)

#define TAPPING_TERM   150                   // The duration, after which, a key is considered held. Default: 200 (ms)
#define TAPPING_TERM_PER_KEY                 // Allow different tapping terms for different keys, using get_tapping_term in keymap.c
#define QUICK_TAP_TERM (TAPPING_TERM - 50)   // Time for "press then hold", for auto-repeat, effecting TT() as well. Default: = TAPPING_TERM
#define QUICK_TAP_TERM_PER_KEY               // Allow different quick-tap terms for different keys, using get_quick_tap_term in keymap.c
#define FLOW_TAP_TERM  (TAPPING_TERM - 25)   // Disables holds when typing quickly. Default: 125 (ms)

// ------------------------------------------------------------------------
// Tap-Hold Flavors
// ------------------------------------------------------------------------
#define PERMISSIVE_HOLD                  // (~ZMK's balanced) Triggers hold if you tap another key while holding it. Bad for Legato typing style, but CHORDAL_HOLD can reduce its impact.
#define PERMISSIVE_HOLD_PER_KEY          // Allow different permissive hold behavior for different keys, using get_permissive_hold in keymap.c
#define HOLD_ON_OTHER_KEY                // (~ZMK's hold-preferred) Compared to the "permissive hold" mode, this mode selects the hold action in more cases.
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY  // Allow different hold-on-other-key behavior for different keys, using get_hold_on_other_key_press in keymap.c
// #define SPECULATIVE_HOLD                 // Bad for accidental modifier activation
// #define IGNORE_MOD_TAP_INTERRUPT         // For rolling on mod-tap keys. It's now the default behavior, hence can comment this.

// ------------------------------------------------------------------------
// Custom Tapping Terms
// ------------------------------------------------------------------------

// Home Row Mods (HRM)
#define HRM_TAP_TERM          (TAPPING_TERM + 90)  // HRM keys tapping TERM
#define HRM_FLOW_TAP_TERM     (FLOW_TAP_TERM)      // Defines how long to wait until you can use HRM keys again.
#define HRM_QUICK_TAP_TERM    (QUICK_TAP_TERM)     // Time after a tap, during which holding the same key results in auto-repeat.
// INDEX Finger
#define INDEX_TAP_TERM        (TAPPING_TERM + 30)
#define INDEX_FLOW_TAP_TERM   (HRM_FLOW_TAP_TERM)
#define INDEX_QUICK_TAP_TERM  (HRM_QUICK_TAP_TERM)
// MEH Finger (Using Index Finger)
#define MEH_TAP_TERM          (TAPPING_TERM + 45)
#define MEH_FLOW_TAP_TERM     (HRM_FLOW_TAP_TERM)
#define MEH_QUICK_TAP_TERM    (HRM_QUICK_TAP_TERM)
// MIDDLE Finger
#define MIDDY_TAP_TERM        (TAPPING_TERM + 60)
#define MIDDY_FLOW_TAP_TERM   (HRM_FLOW_TAP_TERM)
#define MIDDY_QUICK_TAP_TERM  (HRM_QUICK_TAP_TERM)
// RING Finger
#define RINGY_TAP_TERM        (TAPPING_TERM + 90)
#define RINGY_FLOW_TAP_TERM   (HRM_FLOW_TAP_TERM)
#define RINGY_QUICK_TAP_TERM  (HRM_QUICK_TAP_TERM)
// PINKY Finger
#define PINKY_TAP_TERM        (TAPPING_TERM + 120)
#define PINKY_FLOW_TAP_TERM   (HRM_FLOW_TAP_TERM)
#define PINKY_QUICK_TAP_TERM  (HRM_QUICK_TAP_TERM)
// THUMB KEYs
#define THUMB_TAP_TERM        (TAPPING_TERM + 50)  // THUMB keys tapping TERM
#define THUMB_FLOW_TAP_TERM   (TAPPING_TERM)           // Defines how long to wait until you can use THUMB keys again.
#define THUMB_QUICK_TAP_TERM  (QUICK_TAP_TERM)     // Time after a tap, during which holding the same key results in auto-repeat.
// SPACE thumb key
#define SPACE_TAP_TERM        (THUMB_TAP_TERM - 10)
#define SPACE_FLOW_TAP_TERM   (THUMB_FLOW_TAP_TERM)
#define SPACE_QUICK_TAP_TERM  (THUMB_QUICK_TAP_TERM)
// ENTER thumb key
#define ENTER_TAP_TERM        (THUMB_TAP_TERM - 25)
#define ENTER_FLOW_TAP_TERM   (THUMB_FLOW_TAP_TERM)
#define ENTER_QUICK_TAP_TERM  (THUMB_QUICK_TAP_TERM)
// ESC thumb key
#define ESC_TAP_TERM          (THUMB_TAP_TERM)
#define ESC_FLOW_TAP_TERM     (THUMB_FLOW_TAP_TERM)
#define ESC_QUICK_TAP_TERM    (THUMB_QUICK_TAP_TERM)

// ------------------------------------------------------------------------
// Combinations Config
// ------------------------------------------------------------------------
// Combinations, or combos in short, are key combinations that usually include a modifier (e.g., Ctrl+C)

// ........................................................................
// Unilateral (same-sided) Combinations Config
// ........................................................................
// CHORDAL_HOLD is intended to be used with either PERMISSIVE_HOLD or HOLD_ON_OTHER_KEY on HRM keys.
// #define CHORDAL_HOLD  // Constrains holds to opposite-hand combinations => bad for same-sided combinations (e.g., CTL+ALT+T for Terminal).

// ........................................................................
// Bilateral (opposite-sided) Combinations Config
// ........................................................................
// Inspired by sunsaku's, and originally Miryoku's, Bilateral configs.
// https://sunaku.github.io/home-row-mods.html
// https://github.com/manna-harbour/qmk_firmware/pull/56

#define BILATERAL_COMBINATIONS
#define BILATERAL_COMBINATIONS_LIMIT_CHORD_TO_N_KEYS 4 /* GUI, Alt, Ctrl, Shift */
#define BILATERAL_COMBINATIONS_DELAY_MODS_THAT_MATCH MOD_MASK_GUI
#define BILATERAL_COMBINATIONS_DELAY_MATCHED_MODS_BY 120  /* sunsaku's default: 120 */
#define BILATERAL_COMBINATIONS_ALLOW_CROSSOVER_AFTER 80   /* sunsaku's default: 80 */
#define BILATERAL_COMBINATIONS_ALLOW_SAMESIDED_AFTER 500  /* sunsaku's default: 3000 (for only bilateral combos) and 500 (for sime-sided combos, e.g., CTL+SHIFT+T) */
#define BILATERAL_COMBINATIONS_TYPING_STREAK_TIMEOUT 160  /* sunsaku's default: 160 */
#define BILATERAL_COMBINATIONS_TYPING_STREAK_MODMASK (~MOD_MASK_SHIFT)

// ########################################################################
// Split Keyboard Configurations
// ########################################################################
// Sync Layer State, so both halves know which layer is active.
#define SPLIT_LAYER_STATE_ENABLE
// Sync Host LED State (Caps Lock, Num Lock, etc.).
#define SPLIT_LED_STATE_ENABLE
// Mirror master matrix events to the slave.
// Useful for features that react to key events, including cosmetic RGB.
#define SPLIT_TRANSPORT_MIRROR
// This enables transmitting modifier state to the slave half.
#define SPLIT_MODS_ENABLE
// This enables transmitting the keyboard's OS to the slave half, so that the slave can use the correct OS-specific keycodes.
#define SPLIT_TRANSACTION_IDS_USER OS_SYNC

// ########################################################################
// CAPS WORD CONFIGURATION
// ########################################################################
// https://docs.qmk.fm/features/caps-word
// #define CAPS_WORD_INVERT_ON_SHIFT  // Shift does not break CapsWord
#define CAPS_WORD_IDLE_TIMEOUT 5000  // default: 5 seconds. 0 disables timeout and caps word will stay active until you press a non-breaking key.
// Activation methods:
// [1] Activate by pressing Left Shift + Right Shift
#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD
// [2] Activate by double tapping Left Shift
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD

// ########################################################################
// --- Auto OS Detection Configs ---
// ########################################################################
// The below settings can help when switching devices on some KVMs
#define OS_DETECTION_DEBOUNCE 250  // default: 250 (ms)
#define OS_DETECTION_KEYBOARD_RESET
#define OS_DETECTION_SINGLE_REPORT

// ########################################################################
// Mouse Configs
// ########################################################################

// ------------------------------------------------------------------------
// Cursor
// ------------------------------------------------------------------------
#define MOUSEKEY_DELAY               0   // Delay between key press and movement start. Default: 10 ms
#define MOUSEKEY_INTERVAL           16   // Time between cursor movements (ms), lower is faster. Default: 20 ms, use 16 ms for 60 Hz refresh rate (1/60 = 16.666 ms)
#define MOUSEKEY_MOVE_DELTA         16   // Step size. Default: 8
#define MOUSEKEY_MAX_SPEED           5   // Maximum speed. Default: 10. If you lower MOUSEKEY_INTERVAL, you'd better lower this too.
#define MOUSEKEY_TIME_TO_MAX        60   // Time until max speed is reached (ms). Default: 30 ms

// ------------------------------------------------------------------------
// Wheel
// ------------------------------------------------------------------------
#define MOUSEKEY_WHEEL_DELAY         0   // Delay between key press and wheel movment. Default: 10 ms
#define MOUSEKEY_WHEEL_INTERVAL     40   // Time between wheel movements (ms), lower is faster. Default: 80 ms
#define MOUSEKEY_WHEEL_DELTA         1   // Step size. Default: 1
#define MOUSEKEY_WHEEL_MAX_SPEED     8   // Maximum speed. Default: 8
#define MOUSEKEY_WHEEL_TIME_TO_MAX  40   // Time until max speed is reached (ms). Default: 40 ms
