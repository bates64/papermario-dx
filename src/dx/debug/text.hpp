#pragma once

#include "common.h"

#include <stdarg.h>

/// A line of small text.
class DebugText {
public:
    [[gnu::format(printf, 1, 2)]] static DebugText format(const char* fmt, ...);
    static DebugText format_args(const char* fmt, va_list args);

    /// Shortens the text to fit.
    DebugText& fit(s32 maxWidth);

    s32 width() const;
    u32 hash() const;
    void draw(s32 x, s32 y, s32 color = MSG_PAL_WHITE, s32 style = 0) const;

private:
    static constexpr s32 MAX_LENGTH = 127;

    // Starts with a command to set the text size.
    MSG_BIN data[4 + MAX_LENGTH + 1] = { MSG_CHAR_READ_FUNCTION, MSG_READ_FUNC_SIZE, 12, 12, MSG_CHAR_READ_END };
};
