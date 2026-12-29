#ifndef _SCRIPT_API_COMMON_GAME_H_
#define _SCRIPT_API_COMMON_GAME_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param timeFreezeMode
API_CALLABLE(SetTimeFreezeMode);

/// @evtapi
/// @param mode
/// @param bits
API_CALLABLE(ModifyGlobalOverrideFlags);

/// Switches to the specified [game mode](/papermario-dx/engine-systems/game-modes/).
/// @evtapi
/// @param gameMode
API_CALLABLE(SetGameMode);

#ifdef VERSION_PAL
/// @evtapi
/// @param outLanguage
API_CALLABLE(GetLanguage);
#endif

/// Get current [`GameContext`] from [`GameStatus`].
/// Use this to tell whether the script is executing in world or battle.
/// @evtapi
/// @param outGameContext
API_CALLABLE(GetGameContext);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
