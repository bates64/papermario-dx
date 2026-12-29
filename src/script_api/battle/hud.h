#ifndef _SCRIPT_API_BATTLE_HUD_H_
#define _SCRIPT_API_BATTLE_HUD_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param actorID
API_CALLABLE(HPBarToHome);

/// @evtapi
/// @param actorID
API_CALLABLE(HPBarToCurrent);

/// @evtapi
/// @param actorID
/// @param offsetX
/// @param offsetY
API_CALLABLE(SetHPBarOffset);

/// @evtapi
/// @param actorID
/// @param iconOffsetX
/// @param iconOffsetY
/// @param textOffsetX
/// @param textOffsetY
API_CALLABLE(SetActorStatusOffsets);

/// @evtapi
/// Sets the script owner's status offsets, overriding its blueprint's base offsets.
/// @param iconOffsetX
/// @param iconOffsetY
/// @param textOffsetX
/// @param textOffsetY
API_CALLABLE(SetAbsoluteStatusOffsets);

/// @evtapi
/// @param actorID
API_CALLABLE(ShowHealthBar);

/// @evtapi
/// @param actorID
API_CALLABLE(HideHealthBar);

/// @evtapi
/// @param enable
API_CALLABLE(EnableBattleStatusBar);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
