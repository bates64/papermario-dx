#ifndef _SCRIPT_API_COMMON_RUMBLE_H_
#define _SCRIPT_API_COMMON_RUMBLE_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Starts controller rumble without waiting for it to finish.
/// @evtapi
/// @param frequency
/// @param duration Duration in frames.
API_CALLABLE(StartRumbleWithParams);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
