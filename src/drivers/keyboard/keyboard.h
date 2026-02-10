#include "../../port_IO.h"
#include "../../../include/int.h"
#include "../../../include/bool.h"
#include "../../../include/def.h"

/* ============================================================================
 * KEYBOARD DRIVER - Using K_bool only
 * ============================================================================ */

#define KB_DATA_PORT    0x60
#define KB_CTRL_PORT    0x64
#define KB_STATUS_OUTPUT_FULL   0x01
#define KB_STATUS_INPUT_FULL    0x02
#define SCAN_RELEASE    0x80
#define SCAN_LSHIFT     0x2A
#define SCAN_RSHIFT     0x36
#define SCAN_LCTRL      0x1D
#define SCAN_LALT       0x38
#define SCAN_CAPSLOCK   0x3A

typedef enum {
    KEY_PRESSED = 0,
    KEY_RELEASED = 1
} key_event_type_t;

typedef struct {
    uint8_t shift : 1;
    uint8_t ctrl : 1;
    uint8_t alt : 1;
    uint8_t capslock : 1;
} modifier_state_t;

typedef struct {
    uint8_t scancode;
    key_event_type_t type;
    char ascii;
    modifier_state_t modifiers;
} key_event_t;

typedef struct {
    key_event_t event_buffer[256];
    uint16_t head;
    uint16_t tail;
    modifier_state_t modifiers;
    uint8_t last_scancode;
} keyboard_t;

static keyboard_t kb_driver = { 0 };

/* Line input state */
static uint32_t kb_line_count = 0;
static char kb_line_buffer[512];

/* ============================================================================
 * SCANCODE TO ASCII
 * ============================================================================ */

static const char scancode_to_ascii[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
    'q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s',
    'd','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v',
    'b','n','m',',','.','/',0,'*',0,' ',0
};

static const char scancode_to_ascii_shifted[128] = {
    0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b','\t',
    'Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S',
    'D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V',
    'B','N','M','<','>','?',0,'*',0,' ',0
};

static char scancode_to_char(uint8_t scancode, modifier_state_t mods) {
    if (scancode >= 128) return 0;

    const char* table = mods.shift ? scancode_to_ascii_shifted : scancode_to_ascii;
    char c = table[scancode];

    if (mods.capslock && c >= 'a' && c <= 'z') c -= 32;
    else if (mods.capslock && c >= 'A' && c <= 'Z') c += 32;

    return c;
}

/* ============================================================================
 * RING BUFFER
 * ============================================================================ */

static K_bool kb_buffer_push(key_event_t ev) {
    uint16_t next = (kb_driver.head + 1) & 0xFF;
    if (next == kb_driver.tail) return K_false;

    kb_driver.event_buffer[kb_driver.head] = ev;
    kb_driver.head = next;
    return K_true;
}

static K_bool kb_buffer_pop(key_event_t* ev) {
    if (kb_driver.head == kb_driver.tail) return K_false;
    *ev = kb_driver.event_buffer[kb_driver.tail];
    kb_driver.tail = (kb_driver.tail + 1) & 0xFF;
    return K_true;
}

static K_bool kb_has_events(void) {
    return kb_driver.head != kb_driver.tail ? K_true : K_false;
}

/* ============================================================================
 * SCANCODE PROCESSING
 * ============================================================================ */

static void kb_process_scancode(uint8_t scancode) {
    kb_driver.last_scancode = scancode;
    key_event_type_t type = (scancode & SCAN_RELEASE) ? KEY_RELEASED : KEY_PRESSED;
    uint8_t code = scancode & 0x7F;

    switch (code) {
    case SCAN_LSHIFT:
    case SCAN_RSHIFT: kb_driver.modifiers.shift = (type == KEY_PRESSED); break;
    case SCAN_LCTRL:  kb_driver.modifiers.ctrl = (type == KEY_PRESSED); break;
    case SCAN_LALT:   kb_driver.modifiers.alt = (type == KEY_PRESSED); break;
    case SCAN_CAPSLOCK:
        if (type == KEY_PRESSED) kb_driver.modifiers.capslock ^= 1;
        break;
    }

    key_event_t ev;
    ev.scancode = code;
    ev.type = type;
    ev.modifiers = kb_driver.modifiers;
    ev.ascii = scancode_to_char(code, kb_driver.modifiers);

    kb_buffer_push(ev);
}

/* ============================================================================
 * POLLING AND PUBLIC API
 * ============================================================================ */

void keyboard_poll(void) {
    while (inb(KB_CTRL_PORT) & KB_STATUS_OUTPUT_FULL)
        kb_process_scancode(inb(KB_DATA_PORT));
}

void keyboard_init(void) {
    kb_driver.head = 0;
    kb_driver.tail = 0;
    kb_driver.modifiers.shift = 0;
    kb_driver.modifiers.ctrl = 0;
    kb_driver.modifiers.alt = 0;
    kb_driver.modifiers.capslock = 0;
    kb_driver.last_scancode = 0;
    kb_line_count = 0;
}

K_bool keyboard_has_events(void) {
    keyboard_poll();
    return kb_has_events();
}

K_bool keyboard_read_event(key_event_t* ev) {
    keyboard_poll();
    return kb_buffer_pop(ev);
}

char keyboard_read_char(void) {
    key_event_t ev;
    while (K_true) {
        keyboard_poll();
        if (kb_buffer_pop(&ev) == K_true && ev.type == KEY_PRESSED && ev.ascii)
            return ev.ascii;
    }
}

char keyboard_try_read_char(void) {
    key_event_t ev;
    keyboard_poll();
    if (kb_buffer_pop(&ev) == K_true && ev.type == KEY_PRESSED)
        return ev.ascii;
    return 0;
}

/* ============================================================================
 * LINE INPUT
 * ============================================================================ */

uint32_t keyboard_read_line(char* buffer, uint32_t max_len) {
    uint32_t i = 0;
    while (i < max_len - 1) {
        char c = keyboard_read_char();
        if (c == '\n') break;
        if (c < 32 && c != '\t') continue;
        buffer[i++] = c;
    }
    buffer[i] = 0;
    return i;
}

uint32_t keyboard_try_read_line(char* buffer, uint32_t max_len, K_bool* complete) {
    char c;
    *complete = K_false;

    while ((c = keyboard_try_read_char()) != 0) {
        if (c == '\n') {
            buffer[kb_line_count] = 0;
            *complete = K_true;
            kb_line_count = 0;
            return 0;
        }
        if (c < 32 && c != '\t') continue;
        if (kb_line_count < max_len - 1) buffer[kb_line_count++] = c;
    }

    for (uint32_t i = 0; i < kb_line_count; i++) buffer[i] = kb_line_buffer[i];
    buffer[kb_line_count] = 0;

    return kb_line_count;
}

void keyboard_reset_line_reader(void) {
    kb_line_count = 0;
}
