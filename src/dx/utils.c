#include "dx/utils.h"

MSG_BIN dx_ascii_char_to_msg(char in) {
    switch (in) {
        case '\0':
            return MSG_CHAR_READ_END;
        case ' ':
        case '\t':
            return MSG_CHAR_READ_SPACE;
        case '\n':
            return MSG_CHAR_READ_ENDL;
        default:
            if (in < 0x20) {
                return MSG_CHAR_NOTE;
            }
            return in - 0x20;
    }
}

MSG_PTR dx_string_to_msg(MSG_PTR msg, const char* str) {
    while (*str) {
        *msg++ = dx_ascii_char_to_msg(*str++);
    }

    *msg = MSG_CHAR_READ_END;
    return msg;
}

void dx_msg_to_string(char* dest, s32 size, const MSG_BIN* msg) {
    char* end = dest + size - 1;

    while (dest < end && (*msg < MSG_CONTROL_CHAR || *msg == MSG_CHAR_READ_SPACE)) {
        *dest++ = *msg == MSG_CHAR_READ_SPACE ? ' ' : *msg + 0x20;
        msg++;
    }
    *dest = '\0';
}
