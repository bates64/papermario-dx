#ifndef _SCRIPT_API_COMMON_DEMO_H_
#define _SCRIPT_API_COMMON_DEMO_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outState
API_CALLABLE(GetDemoState);

/// @evtapi
/// @param buttons
API_CALLABLE(DemoPressButton);

/// @evtapi
/// @param buttons
API_CALLABLE(DemoReleaseButton);

/// @evtapi
/// @param buttons
API_CALLABLE(DemoSetButtons);

/// @evtapi
/// @param radius
/// @param angle
API_CALLABLE(DemoJoystickRadial);

/// @evtapi
/// @param leftRight
/// @param upDown
API_CALLABLE(DemoJoystickXY);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
