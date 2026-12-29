#ifndef _SCRIPT_API_BATTLE_STAGE_H_
#define _SCRIPT_API_BATTLE_STAGE_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param enable
API_CALLABLE(EnableBattleFloorReflections);

/// @evtapi
/// @param mode
API_CALLABLE(SetDarknessMode);

/// @evtapi
/// @param visible
API_CALLABLE(SetForegroundModelsVisibleUnchecked);

/// @evtapi
/// @param visible
API_CALLABLE(SetForegroundModelsVisible);

/// @evtapi
/// @param rate
API_CALLABLE(SetEndBattleFadeOutRate);

/// @evtapi
/// @param outLayer
/// @param outIsLight
API_CALLABLE(GetDarknessStatus);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
