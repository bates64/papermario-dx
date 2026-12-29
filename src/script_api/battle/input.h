#ifndef _SCRIPT_API_BATTLE_INPUT_H_
#define _SCRIPT_API_BATTLE_INPUT_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param mask
API_CALLABLE(SetBattleInputMask);

/// @evtapi
/// @param down
/// @param pressed
/// @param held
API_CALLABLE(SetBattleInputButtons);

/// @evtapi
/// @param buttons
/// @param outResult
API_CALLABLE(CheckButtonPress);

/// @evtapi
/// @param buttons
/// @param outResult
API_CALLABLE(CheckButtonHeld);

/// @evtapi
/// @param buttons
/// @param outResult
API_CALLABLE(CheckButtonDown);

/// @evtapi
/// @param outCategory
/// @param outItem
/// @param outMove
API_CALLABLE(GetMenuSelection);

/// @evtapi
/// @param outMoveID
API_CALLABLE(GetSelectedMoveID);

/// @evtapi
/// @param flags
API_CALLABLE(SetBattleMenuEnabledFlags);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
