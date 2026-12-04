#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include <xkbcommon/xkbcommon.h>
#include "../input.h"
#include "../error.h"

extern struct wl_keyboard *keyboard;
extern struct wl_seat *seat;

extern bool game_exit_flag;

// KEY TABLE, for keyboards, DUH

typedef enum {
    KEY_NONE = 0,

    /* --- Letters (US QWERTY physical positions) --- */
    KEY_A,              /* XKB: AC01 */
    KEY_B,              /* XKB: AB05 */
    KEY_C,              /* XKB: AB03 */
    KEY_D,              /* XKB: AC03 */
    KEY_E,              /* XKB: AD03 */
    KEY_F,              /* XKB: AC04 */
    KEY_G,              /* XKB: AC05 */
    KEY_H,              /* XKB: AC06 */
    KEY_I,              /* XKB: AD08 */
    KEY_J,              /* XKB: AC07 */
    KEY_K,              /* XKB: AC08 */
    KEY_L,              /* XKB: AC09 */
    KEY_M,              /* XKB: AB07 */
    KEY_N,              /* XKB: AB06 */
    KEY_O,              /* XKB: AD09 */
    KEY_P,              /* XKB: AD10 */
    KEY_Q,              /* XKB: AD01 */
    KEY_R,              /* XKB: AD04 */
    KEY_S,              /* XKB: AC02 */
    KEY_T,              /* XKB: AD05 */
    KEY_U,              /* XKB: AD07 */
    KEY_V,              /* XKB: AB04 */
    KEY_W,              /* XKB: AD02 */
    KEY_X,              /* XKB: AB02 */
    KEY_Y,              /* XKB: AD06 */
    KEY_Z,              /* XKB: AB01 */

    /* --- Number Row --- */
    KEY_1,              /* XKB: AE01 */
    KEY_2,              /* XKB: AE02 */
    KEY_3,              /* XKB: AE03 */
    KEY_4,              /* XKB: AE04 */
    KEY_5,              /* XKB: AE05 */
    KEY_6,              /* XKB: AE06 */
    KEY_7,              /* XKB: AE07 */
    KEY_8,              /* XKB: AE08 */
    KEY_9,              /* XKB: AE09 */
    KEY_0,              /* XKB: AE10 */

    /* --- Core Control & Editing --- */
    KEY_RETURN,         /* XKB: RTRN (Enter) */
    KEY_ESCAPE,         /* XKB: ESC */
    KEY_BACKSPACE,      /* XKB: BKSP */
    KEY_TAB,            /* XKB: TAB */
    KEY_SPACE,          /* XKB: SPCE */

    /* --- Punctuation & Symbols (ANSI / JIS / ISO shared positions) --- */
    KEY_MINUS,          /* XKB: AE11 (- / _) */
    KEY_EQUALS,         /* XKB: AE12 (= / + on ANSI, ^ / ~ on JIS) */
    KEY_LEFTBRACKET,    /* XKB: AD11 ([ on ANSI, @ on JIS) */
    KEY_RIGHTBRACKET,   /* XKB: AD12 (] on ANSI, [ on JIS) */
    KEY_BACKSLASH,      /* XKB: BKSL (\ on ANSI, ] on JIS) */
    KEY_NONUSHASH,      /* XKB: AC12 (# / ~ next to Enter on ISO & JIS) */
    KEY_SEMICOLON,      /* XKB: AC10 (; / :) */
    KEY_APOSTROPHE,     /* XKB: AC11 (' / " on ANSI, : / * on JIS) */
    KEY_GRAVE,          /* XKB: TLDE (` / ~ on ANSI, Hankaku/Zenkaku on JIS) */
    KEY_COMMA,          /* XKB: AB08 (, / <) */
    KEY_PERIOD,         /* XKB: AB09 (. / >) */
    KEY_SLASH,          /* XKB: AB10 (/ / ?) */

    /* --- Locks & Function Keys --- */
    KEY_CAPSLOCK,       /* XKB: CAPS (Eisu on JIS) */
    KEY_F1,             /* XKB: FK01 */
    KEY_F2,             /* XKB: FK02 */
    KEY_F3,             /* XKB: FK03 */
    KEY_F4,             /* XKB: FK04 */
    KEY_F5,             /* XKB: FK05 */
    KEY_F6,             /* XKB: FK06 */
    KEY_F7,             /* XKB: FK07 */
    KEY_F8,             /* XKB: FK08 */
    KEY_F9,             /* XKB: FK09 */
    KEY_F10,            /* XKB: FK10 */
    KEY_F11,            /* XKB: FK11 */
    KEY_F12,            /* XKB: FK12 */

    /* --- System & Navigation Cluster --- */
    KEY_PRINTSCREEN,    /* XKB: PRSC */
    KEY_SCROLLLOCK,     /* XKB: SCLK */
    KEY_PAUSE,          /* XKB: PAUS */
    KEY_INSERT,         /* XKB: INS */
    KEY_HOME,           /* XKB: HOME */
    KEY_PAGEUP,         /* XKB: PGUP */
    KEY_DELETE,         /* XKB: DELE */
    KEY_END,            /* XKB: END */
    KEY_PAGEDOWN,       /* XKB: PGDN */
    KEY_RIGHT,          /* XKB: RGHT */
    KEY_LEFT,           /* XKB: LEFT */
    KEY_DOWN,           /* XKB: DOWN */
    KEY_UP,             /* XKB: UP */

    /* --- Numpad --- */
    KEY_NUMLOCK,        /* XKB: NMLK */
    KEY_KP_DIVIDE,      /* XKB: KPDV */
    KEY_KP_MULTIPLY,    /* XKB: KPMU */
    KEY_KP_MINUS,       /* XKB: KPSU */
    KEY_KP_PLUS,        /* XKB: KPAD */
    KEY_KP_ENTER,       /* XKB: KPEN */
    KEY_KP_1,           /* XKB: KP1 */
    KEY_KP_2,           /* XKB: KP2 */
    KEY_KP_3,           /* XKB: KP3 */
    KEY_KP_4,           /* XKB: KP4 */
    KEY_KP_5,           /* XKB: KP5 */
    KEY_KP_6,           /* XKB: KP6 */
    KEY_KP_7,           /* XKB: KP7 */
    KEY_KP_8,           /* XKB: KP8 */
    KEY_KP_9,           /* XKB: KP9 */
    KEY_KP_0,           /* XKB: KP0 */
    KEY_KP_PERIOD,      /* XKB: KPDL */
    KEY_KP_COMMA,       /* XKB: KPCO (Brazilian ABNT / JIS numpad comma) */

    /* --- International, Regional & Extra Keys --- */
    KEY_MACRO,          /* XKB: LSGT (Macro on Fujitsu QWERTZ; < > | on ISO keyboards) */
    KEY_APPLICATION,    /* XKB: COMP / MENU (Context Menu key) */
    KEY_RO,             /* XKB: AB11 (JIS Ro: \ / _ left of Right Shift; Brazilian /) */
    KEY_HIRAKATA,       /* XKB: HKTG (JIS Katakana/Hiragana/Romaji right of Space) */
    KEY_YEN,            /* XKB: AE13 (JIS Yen: ¥ / | left of Backspace) */
    KEY_HENKAN,         /* XKB: HENK (JIS Henkan / Convert right of Space) */
    KEY_MUHENKAN,       /* XKB: MUHE (JIS Muhenkan / Non-Convert left of Space) */
    KEY_HANGUL,         /* XKB: HNGL (Korean Hangul/English toggle) */
    KEY_HANJA,          /* XKB: HJCV (Korean Hanja conversion) */

    /* --- Modifiers --- */
    KEY_LCTRL,          /* XKB: LCTL */
    KEY_LSHIFT,         /* XKB: LFSH */
    KEY_LALT,           /* XKB: LALT */
    KEY_LSUPER,         /* XKB: LWIN (Windows / Command / Super) */
    KEY_RCTRL,          /* XKB: RCTL */
    KEY_RSHIFT,         /* XKB: RTSH */
    KEY_RALT,           /* XKB: RALT (AltGr on European ISO) */
    KEY_RSUPER,         /* XKB: RWIN */
} key_scancode;

typedef struct {
    const char  *xkb_name;
    key_scancode scancode;
} xkb_scancode_map_entry;

static const xkb_scancode_map_entry XKB_SCANCODE_MAP[] = {
    /* --- Letters (US QWERTY physical positions) --- */
    { "AC01", KEY_A },
    { "AB05", KEY_B },
    { "AB03", KEY_C },
    { "AC03", KEY_D },
    { "AD03", KEY_E },
    { "AC04", KEY_F },
    { "AC05", KEY_G },
    { "AC06", KEY_H },
    { "AD08", KEY_I },
    { "AC07", KEY_J },
    { "AC08", KEY_K },
    { "AC09", KEY_L },
    { "AB07", KEY_M },
    { "AB06", KEY_N },
    { "AD09", KEY_O },
    { "AD10", KEY_P },
    { "AD01", KEY_Q },
    { "AD04", KEY_R },
    { "AC02", KEY_S },
    { "AD05", KEY_T },
    { "AD07", KEY_U },
    { "AB04", KEY_V },
    { "AD02", KEY_W },
    { "AB02", KEY_X },
    { "AD06", KEY_Y },
    { "AB01", KEY_Z },

    /* --- Number Row --- */
    { "AE01", KEY_1 },
    { "AE02", KEY_2 },
    { "AE03", KEY_3 },
    { "AE04", KEY_4 },
    { "AE05", KEY_5 },
    { "AE06", KEY_6 },
    { "AE07", KEY_7 },
    { "AE08", KEY_8 },
    { "AE09", KEY_9 },
    { "AE10", KEY_0 },

    /* --- Core Control & Editing --- */
    { "RTRN", KEY_RETURN },
    { "ESC",  KEY_ESCAPE },
    { "BKSP", KEY_BACKSPACE },
    { "TAB",  KEY_TAB },
    { "SPCE", KEY_SPACE },

    /* --- Punctuation & Symbols --- */
    { "AE11", KEY_MINUS },
    { "AE12", KEY_EQUALS },
    { "AD11", KEY_LEFTBRACKET },
    { "AD12", KEY_RIGHTBRACKET },
    { "BKSL", KEY_BACKSLASH },
    { "AC12", KEY_NONUSHASH },
    { "AC10", KEY_SEMICOLON },
    { "AC11", KEY_APOSTROPHE },
    { "TLDE", KEY_GRAVE },
    { "AB08", KEY_COMMA },
    { "AB09", KEY_PERIOD },
    { "AB10", KEY_SLASH },

    /* --- Locks & Function Keys --- */
    { "CAPS", KEY_CAPSLOCK },
    { "FK01", KEY_F1 },
    { "FK02", KEY_F2 },
    { "FK03", KEY_F3 },
    { "FK04", KEY_F4 },
    { "FK05", KEY_F5 },
    { "FK06", KEY_F6 },
    { "FK07", KEY_F7 },
    { "FK08", KEY_F8 },
    { "FK09", KEY_F9 },
    { "FK10", KEY_F10 },
    { "FK11", KEY_F11 },
    { "FK12", KEY_F12 },

    /* --- System & Navigation Cluster --- */
    { "PRSC", KEY_PRINTSCREEN },
    { "SCLK", KEY_SCROLLLOCK },
    { "PAUS", KEY_PAUSE },
    { "INS",  KEY_INSERT },
    { "HOME", KEY_HOME },
    { "PGUP", KEY_PAGEUP },
    { "DELE", KEY_DELETE },
    { "END",  KEY_END },
    { "PGDN", KEY_PAGEDOWN },
    { "RGHT", KEY_RIGHT },
    { "LEFT", KEY_LEFT },
    { "DOWN", KEY_DOWN },
    { "UP",   KEY_UP },

    /* --- Numpad --- */
    { "NMLK", KEY_NUMLOCK },
    { "KPDV", KEY_KP_DIVIDE },
    { "KPMU", KEY_KP_MULTIPLY },
    { "KPSU", KEY_KP_MINUS },
    { "KPAD", KEY_KP_PLUS },
    { "KPEN", KEY_KP_ENTER },
    { "KP1",  KEY_KP_1 },
    { "KP2",  KEY_KP_2 },
    { "KP3",  KEY_KP_3 },
    { "KP4",  KEY_KP_4 },
    { "KP5",  KEY_KP_5 },
    { "KP6",  KEY_KP_6 },
    { "KP7",  KEY_KP_7 },
    { "KP8",  KEY_KP_8 },
    { "KP9",  KEY_KP_9 },
    { "KP0",  KEY_KP_0 },
    { "KPDL", KEY_KP_PERIOD },
    { "KPCO", KEY_KP_COMMA },

    /* --- International, Regional & Extra Keys --- */
    { "LSGT", KEY_MACRO },
    { "COMP", KEY_APPLICATION },
    { "MENU", KEY_APPLICATION }, /* Common XKB alias for COMP */
    { "AB11", KEY_RO },
    { "HKTG", KEY_HIRAKATA },
    { "AE13", KEY_YEN },
    { "HENK", KEY_HENKAN },
    { "MUHE", KEY_MUHENKAN },
    { "HNGL", KEY_HANGUL },
    { "HJCV", KEY_HANJA },

    /* --- Modifiers --- */
    { "LCTL", KEY_LCTRL },
    { "LFSH", KEY_LSHIFT },
    { "LALT", KEY_LALT },
    { "LWIN", KEY_LSUPER },
    { "LMTA", KEY_LSUPER },      /* Common XKB alias for LWIN */
    { "RCTL", KEY_RCTRL },
    { "RTSH", KEY_RSHIFT },
    { "RALT", KEY_RALT },
    { "RWIN", KEY_RSUPER },
    { "RMTA", KEY_RSUPER },      /* Common XKB alias for RWIN */
};

#define XKB_SCANCODE_MAP_COUNT (sizeof(XKB_SCANCODE_MAP) / sizeof(XKB_SCANCODE_MAP[0]))

struct client_xkb_state {
    struct xkb_context *context;
    struct xkb_keymap *keymap;
    struct xkb_state *state;

    key_scancode scancode_lut[256];
};

uint8_t input_byte;

key_scancode xkb_name_to_scancode(const char* name){
    if (!name) return KEY_NONE;

    for (int i = 0; i < XKB_SCANCODE_MAP_COUNT; i++)
        if (strcmp(name, XKB_SCANCODE_MAP[i].xkb_name) == 0)
                return XKB_SCANCODE_MAP[i].scancode;
    return KEY_NONE;
}

void populate_scancode_lut(struct xkb_keymap *keymap,
        key_scancode lut[static 256]){
    memset(lut, KEY_NONE, sizeof(key_scancode) * 256);
    if (!keymap) return;

    xkb_keycode_t min_keycode = xkb_keymap_min_keycode(keymap);
    xkb_keycode_t max_keycode = xkb_keymap_max_keycode(keymap);
    if (max_keycode >= 256) max_keycode = 255;

    for (xkb_keycode_t keycode = min_keycode; keycode <= max_keycode; keycode++)
        lut[keycode] = xkb_name_to_scancode(xkb_keymap_key_get_name(keymap, keycode));
}

key_scancode key_left = KEY_LEFT;
key_scancode key_right = KEY_RIGHT;
key_scancode key_up = KEY_UP;
key_scancode key_down = KEY_DOWN;
key_scancode key_jump = KEY_Z;
key_scancode key_sprint = KEY_X;
key_scancode key_attack_melee = KEY_C;
key_scancode key_attack_ranged = KEY_V;

void keyboard_keymap(void* data, struct wl_keyboard* keyboard, uint32_t format,
        int32_t fd, uint32_t size) {
    struct client_xkb_state *state = data;
    if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1){
        close(fd);
        handle_init_error("Unsupported keymap information format",
                "keyboard_keymap (input.c)");
    }
    void *keymap_shmem = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (keymap_shmem == MAP_FAILED) {
        close(fd);
        handle_init_error("Could not allocate a buffer for the keymap",
                "keyboard_keymap (input.c)");
    }

    if (state->keymap) xkb_keymap_unref(state->keymap);
    if (state->state) xkb_state_unref(state->state);

    state->keymap = xkb_keymap_new_from_string(state->context, keymap_shmem,
            XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
    munmap(keymap_shmem, size);
    close(fd);

    state->state = xkb_state_new(state->keymap);
    populate_scancode_lut(state->keymap, state->scancode_lut);
}

void keyboard_enter(void* data, struct wl_keyboard* keyboard, uint32_t serial,
        struct wl_surface* surface, struct wl_array* keys) {
	
}

void keyboard_leave(void* data, struct wl_keyboard* keyboard, uint32_t serial,
        struct wl_surface* surface) {
	
}

void keyboard_key(void* data, struct wl_keyboard* keyboard, uint32_t serial,
        uint32_t time, uint32_t key, uint32_t key_state) {
    struct client_xkb_state *state = data;

    uint32_t keycode = key + 8;
    if (keycode >= 256) return;
    
    key_scancode scancode = state->scancode_lut[keycode];
    if (scancode == KEY_NONE) return;

    if (scancode == KEY_ESCAPE) { game_exit_flag = true; return; }
    switch (key_state) {
        case WL_KEYBOARD_KEY_STATE_PRESSED:
            if (scancode == key_left)          input_byte ^= CONTROL_LEFT;
            if (scancode == key_right)         input_byte ^= CONTROL_RIGHT;
            if (scancode == key_up)            input_byte ^= CONTROL_UP;
            if (scancode == key_down)          input_byte ^= CONTROL_DOWN;
            if (scancode == key_jump)          input_byte ^= CONTROL_JUMP;
            if (scancode == key_sprint)        input_byte ^= CONTROL_SPRINT;
            if (scancode == key_attack_melee)  input_byte ^= CONTROL_ATTACK_MELEE;
            if (scancode == key_attack_ranged) input_byte ^= CONTROL_ATTACK_RANGED;
        break;
        case WL_KEYBOARD_KEY_STATE_RELEASED:
            if (scancode == key_left)          input_byte &= ~(CONTROL_LEFT);
            if (scancode == key_right)         input_byte &= ~(CONTROL_RIGHT);
            if (scancode == key_up)            input_byte &= ~(CONTROL_UP);
            if (scancode == key_down)          input_byte &= ~(CONTROL_DOWN);
            if (scancode == key_jump)          input_byte &= ~(CONTROL_JUMP);
            if (scancode == key_sprint)        input_byte &= ~(CONTROL_SPRINT);
            if (scancode == key_attack_melee)  input_byte &= ~(CONTROL_ATTACK_MELEE);
            if (scancode == key_attack_ranged) input_byte &= ~(CONTROL_ATTACK_RANGED);
        break;
        default: return;
    }
}

void keyboard_modifiers(void* data, struct wl_keyboard* keyboard,
        uint32_t serial, uint32_t depressed, uint32_t latched, uint32_t locked,
        uint32_t group) {
	
}

void keyboard_repeat_info(void* data, struct wl_keyboard* keyboard, int32_t rate, int32_t delete) {
	
}

struct wl_keyboard_listener keyboard_listener = {
    .keymap = keyboard_keymap,
    .enter = keyboard_enter,
    .leave = keyboard_leave,
    .key = keyboard_key,
    .modifiers = keyboard_modifiers,
    .repeat_info = keyboard_repeat_info
};

void seat_capabilities(void *data, struct wl_seat *seat, uint32_t capabilities){
    struct client_xkb_state *xkb_state = malloc(sizeof(struct client_xkb_state));
    xkb_state->keymap = NULL;
    xkb_state->state = NULL;
    xkb_state->context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    if (!xkb_state->context) handle_init_error(
            "Could not create a new xkbcommon context",
            "seat_capabilities (input.c)");
    memset(xkb_state->scancode_lut, KEY_NONE, 256);
    if (capabilities * WL_SEAT_CAPABILITY_KEYBOARD && !keyboard) {
        keyboard = wl_seat_get_keyboard(seat);
        wl_keyboard_add_listener(keyboard, &keyboard_listener, xkb_state);
    }
}

void seat_name(void *data, struct wl_seat *seat, const char *name){
}

struct wl_seat_listener seat_listener = {
	.capabilities = seat_capabilities,
	.name = seat_name
};

void input_init(void){
    // done during render_init, where Wayland is being initialized in entirety
}
unsigned char input_collect(void){
    // actual collection done in Wayland event handlers (see above)
    return input_byte;
}
