#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/text.hpp"
#include "dx/utils.h"
#include "libc/xstdio.h"

#include <string.h>

static char* formatEnd;

static char* write_formatted(char* dest, const char* src, size_t count) {
    count = MIN(count, (size_t) (formatEnd - dest));
    return (char*) memcpy(dest, src, count) + count;
}

DebugText DebugText::format(const char* fmt, ...) {
    va_list args;

    va_start(args, fmt);
    DebugText text = format_args(fmt, args);
    va_end(args);
    return text;
}

DebugText DebugText::format_args(const char* fmt, va_list args) {
    DebugText text;
    char string[MAX_LENGTH + 1];

    formatEnd = &string[MAX_LENGTH];
    s32 length = _Printf(write_formatted, string, fmt, args);
    string[CLAMP(length, 0, MAX_LENGTH)] = '\0';
    dx_string_to_msg(&text.data[4], string);
    return text;
}

DebugText& DebugText::fit(s32 maxWidth) {
    s32 end = 4;

    while (data[end] != MSG_CHAR_READ_END) {
        end++;
    }
    while (end > 4 + 3 && width() > maxWidth) {
        end--;
        dx_string_to_msg(&data[end - 3], "...");
    }
    return *this;
}

s32 DebugText::width() const {
    return get_msg_width((s32) data, MSG_FONT_NORMAL);
}

u32 DebugText::hash() const {
    u32 result = 0;

    for (s32 i = 4; data[i] != MSG_CHAR_READ_END; i++) {
        result = result * 31 + data[i] + 1;
    }
    return result;
}

void DebugText::draw(s32 x, s32 y, s32 color, s32 style) const {
    draw_msg((s32) data, x, y, 255, color, style);
}

#endif
