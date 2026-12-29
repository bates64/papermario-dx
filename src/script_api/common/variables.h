#ifndef _SCRIPT_API_COMMON_VARIABLES_H_
#define _SCRIPT_API_COMMON_VARIABLES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param dest
/// @param src
API_CALLABLE(SetValueByRef);

/// @evtapi
/// @param src
/// @param outDest
API_CALLABLE(GetValueByRef);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
