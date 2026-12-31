#include "common.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

MSG_PTR dx_string_to_msg(MSG_PTR msg, const char* str);
MSG_BIN dx_ascii_char_to_msg(char in);
/// Reverses dx_string_to_msg, stopping at the first control code or when `dest` is full.
void dx_msg_to_string(char* dest, s32 size, const MSG_BIN* msg);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif
