#ifndef _SCRIPT_API_COMMON_HUD_H_
#define _SCRIPT_API_COMMON_HUD_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param enabled
API_CALLABLE(EnableWorldStatusBar);

/// @evtapi
/// @param show
API_CALLABLE(ShowWorldStatusBar);

/// @evtapi
/// @param show
API_CALLABLE(ShowCoinCounter);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
