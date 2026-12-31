#include "common.h"
#include "libc/xstdio.h"
#if DX_DEBUG_MENU
#include "qsort.h"
#include "dx/utils.h"

extern const s32 DefaultColor;

#define DEBUG_CONSOLE_DEFAULT_TIMELEFT 120
#define DEBUG_CONSOLE_MSG_BUF_SIZE 128

typedef struct DebugConsoleLine {
    u32 hash;
    s32 timeLeft;
    MSG_BIN buf[DEBUG_CONSOLE_MSG_BUF_SIZE];
} DebugConsoleLine;

DebugConsoleLine DebugConsoleLine0 = { 0 };
DebugConsoleLine DebugConsoleLine1 = { 0 };
DebugConsoleLine DebugConsoleLine2 = { 0 };
DebugConsoleLine DebugConsoleLine3 = { 0 };
DebugConsoleLine DebugConsoleLine4 = { 0 };
DebugConsoleLine DebugConsoleLine5 = { 0 };
DebugConsoleLine DebugConsoleLine6 = { 0 };
DebugConsoleLine DebugConsoleLine7 = { 0 };

DebugConsoleLine *DebugConsole[8] = {
    &DebugConsoleLine0,
    &DebugConsoleLine1,
    &DebugConsoleLine2,
    &DebugConsoleLine3,
    &DebugConsoleLine4,
    &DebugConsoleLine5,
    &DebugConsoleLine6,
    &DebugConsoleLine7,
};

u32 dx_debug_hash_location(const char* filename, s32 line) {
    u32 hash = 5381;
    s32 c;

    while ((c = *filename++)) {
        hash = ((hash << 5) + hash) + c;
    }

    hash = ((hash << 5) + hash) + line;

    // hash zero is reserved for messages which bypass source deduplication
    if (hash == 0) {
        hash = 1;
    }

    return hash;
}

static char* DebugPrintEnd;

// Stops at DebugPrintEnd, so a long message is cut short instead of overflowing.
static char* proutSprintf(char* dst, const char* src, size_t count) {
    if (count > (size_t) (DebugPrintEnd - dst)) {
        count = DebugPrintEnd - dst;
    }
    return (char*) memcpy((u8*) dst, (u8*) src, count) + count;
}

static s32 dx_debug_get_escape_color(char code) {
    switch (code) {
        case 'r':
            return MSG_PAL_RED;
        case 'b':
            return MSG_PAL_BLUE;
        case 'y':
            return MSG_PAL_YELLOW;
        case 'g':
            return MSG_PAL_GREEN;
        case 'd':
            return DefaultColor;
        default:
            return -1;
    }
}

static void dx_debug_string_to_msg(u8* msg, s32 msgSize, const char* str) {
    s32 pos = 0;

    while (*str != '\0') {
        s32 color = -1;

        if (*str == '\\') {
            if (str[1] == '\\') {
                str++;
            } else {
                color = dx_debug_get_escape_color(str[1]);
            }
        }

        if (color >= 0) {
            ASSERT(pos + 3 < msgSize);
            if (pos + 3 >= msgSize) {
                break;
            }
            msg[pos++] = MSG_CHAR_READ_FUNCTION;
            msg[pos++] = MSG_READ_FUNC_COLOR;
            msg[pos++] = color;
            str += 2;
        } else {
            ASSERT(pos + 1 < msgSize);
            if (pos + 1 >= msgSize) {
                break;
            }
            msg[pos++] = dx_ascii_char_to_msg(*str++);
        }
    }

    msg[pos] = MSG_CHAR_READ_END;
}

static void dx_debug_vprintf(const char* filename, s32 line, b32 deduplicate, const char* fmt, va_list args) {
    char fmtBuf[DEBUG_CONSOLE_MSG_BUF_SIZE];
    DebugPrintEnd = &fmtBuf[ARRAY_COUNT(fmtBuf) - 1];
    s32 len = _Printf(&proutSprintf, fmtBuf, fmt, args);
    // leave room for the console line's four-byte header and terminator
    if (len > DEBUG_CONSOLE_MSG_BUF_SIZE - 5) {
        printf("warning: debug_printf too long: %ld / %d\n", len, DEBUG_CONSOLE_MSG_BUF_SIZE - 5);
        len = DEBUG_CONSOLE_MSG_BUF_SIZE - 5;
    }
    if (len >= 0) {
        fmtBuf[len] = 0;
    }

    // Also print to serial
    printf("%s\n", fmtBuf);

    u32 hash = 0;
    s32 matchedLine = -1;
    s32 idx;

    if (deduplicate) {
        hash = dx_debug_hash_location(filename, line);

        // find a line with the matching source-location hash
        for (idx = 0; idx < ARRAY_COUNT(DebugConsole); idx++) {
            if (DebugConsole[idx]->hash == hash) {
                matchedLine = idx;
                break;
            }
        }
    }

    // find an empty line or evict the oldest
    if (matchedLine == -1) {
        if (deduplicate) {
            s32 minTimeLeft = DEBUG_CONSOLE_DEFAULT_TIMELEFT;

            for (idx = 0; idx < ARRAY_COUNT(DebugConsole); idx++) {
                if (DebugConsole[idx]->timeLeft == 0) {
                    matchedLine = idx;
                    break;
                }
                if (DebugConsole[idx]->timeLeft < minTimeLeft) {
                    minTimeLeft = DebugConsole[idx]->timeLeft;
                    matchedLine = idx;
                }
            }
        } else {
            s32 minTimeLeft = DebugConsole[0]->timeLeft;

            matchedLine = 0;
            for (idx = 1; idx < ARRAY_COUNT(DebugConsole); idx++) {
                if (DebugConsole[idx]->timeLeft <= minTimeLeft) {
                    minTimeLeft = DebugConsole[idx]->timeLeft;
                    matchedLine = idx;
                }
            }
        }

        // always-print messages use pointer order to preserve every distinct
        // call in a burst, retaining the newest eight messages when full
        if (!deduplicate && matchedLine != 0) {
            DebugConsoleLine* selectedLine = DebugConsole[matchedLine];

            for (idx = matchedLine; idx > 0; idx--) {
                DebugConsole[idx] = DebugConsole[idx - 1];
            }
            DebugConsole[0] = selectedLine;
            matchedLine = 0;
        }
    }

    if (matchedLine == -1) {
        return;
    }

    // update the console line entry
    DebugConsole[matchedLine]->buf[0] = MSG_CHAR_READ_FUNCTION;
    DebugConsole[matchedLine]->buf[1] = MSG_READ_FUNC_SIZE;
    DebugConsole[matchedLine]->buf[2] = 12;
    DebugConsole[matchedLine]->buf[3] = 12;

    dx_debug_string_to_msg(&DebugConsole[matchedLine]->buf[4], DEBUG_CONSOLE_MSG_BUF_SIZE - 4, fmtBuf);

    DebugConsole[matchedLine]->hash = hash;
    DebugConsole[matchedLine]->timeLeft = DEBUG_CONSOLE_DEFAULT_TIMELEFT;
}

void dx_hashed_debug_printf(const char* filename, s32 line, const char* fmt, ...) {
    va_list args;

    va_start(args, fmt);
    dx_debug_vprintf(filename, line, true, fmt, args);
    va_end(args);
}

void dx_unhashed_debug_printf(const char* fmt, ...) {
    va_list args;

    va_start(args, fmt);
    dx_debug_vprintf(nullptr, 0, false, fmt, args);
    va_end(args);
}

API_CALLABLE(_dxDebugIntPrintf) {
    Bytecode* args = script->ptrReadPos;
    s32 i[8];
    s32 nargs = 0;
    s32 idx;

    char* filename = (char*) *args++;
    s32 line = *args++;
    char* fmt = (char*) *args++;

    for (idx = 0; idx < 8; idx++) {
        s32 var = *args++;
        if (var == 0) {
            break;
        }
        i[idx] = evt_get_variable(script, var);
        nargs++;
    }

    switch (nargs) {
        case 0:
            dx_hashed_debug_printf(filename, line, fmt);
            break;
        case 1:
            dx_hashed_debug_printf(filename, line, fmt, i[0]);
            break;
        case 2:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1]);
            break;
        case 3:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1], i[2]);
            break;
        case 4:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1], i[2], i[3]);
            break;
        case 5:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1], i[2], i[3], i[4]);
            break;
        case 6:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1], i[2], i[3], i[4], i[5]);
            break;
        case 7:
            dx_hashed_debug_printf(filename, line, fmt, i[0], i[1], i[2], i[3], i[4], i[5], i[6]);
            break;
    }

    return ApiStatus_DONE2;
}

API_CALLABLE(_dxDebugFloatPrintf) {
    Bytecode* args = script->ptrReadPos;
    f32 f[8];
    s32 nargs = 0;
    s32 idx;

    char* filename = (char*) *args++;
    s32 line = *args++;
    char* fmt = (char*) *args++;

    for (idx = 0; idx < 8; idx++) {
        s32 var = *args++;
        if (var == 0) {
            break;
        }
        f[idx] = evt_get_float_variable(script, var);
        nargs++;
    }

    switch (nargs) {
        case 0:
            dx_hashed_debug_printf(filename, line, fmt);
            break;
        case 1:
            dx_hashed_debug_printf(filename, line, fmt, f[0]);
            break;
        case 2:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1]);
            break;
        case 3:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1], f[2]);
            break;
        case 4:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1], f[2], f[3]);
            break;
        case 5:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1], f[2], f[3], f[4]);
            break;
        case 6:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1], f[2], f[3], f[4], f[5]);
            break;
        case 7:
            dx_hashed_debug_printf(filename, line, fmt, f[0], f[1], f[2], f[3], f[4], f[5], f[6]);
            break;
    }

    return ApiStatus_DONE2;
}

void dx_debug_console_main() {
    DebugConsoleLine* temp;
    s32 idx;

#define LESS(i, j) DebugConsole[i]->timeLeft > DebugConsole[j]->timeLeft
#define SWAP(i, j) temp = DebugConsole[i], DebugConsole[i] = DebugConsole[j], DebugConsole[j] = temp
    s32 count = ARRAY_COUNT(DebugConsole);
    QSORT(count, LESS, SWAP);
#undef LESS
#undef SWAP

    for (idx = 0; idx < ARRAY_COUNT(DebugConsole); idx++) {
        s32 timeLeft = DebugConsole[idx]->timeLeft;

        if (timeLeft > 0) {
            s32 alpha = 254;
            if (timeLeft < 20) {
                alpha = round(254 * (timeLeft / 20.0f));
            }

            draw_msg((s32) DebugConsole[idx]->buf, 32, 200 - 15 * idx, alpha, DefaultColor, 0);
            DebugConsole[idx]->timeLeft--;
        }
    }
}

#endif
