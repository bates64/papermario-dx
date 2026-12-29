#ifndef _SCRIPT_API_BATTLE_STATE_H_
#define _SCRIPT_API_BATTLE_STATE_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outPhase
API_CALLABLE(GetBattlePhase);

/// @evtapi
/// @param freeze
API_CALLABLE(FreezeBattleState);

/// @evtapi
/// @param outFlags
API_CALLABLE(GetBattleFlags);

/// @evtapi
/// @param flags
/// @param mode
API_CALLABLE(SetBattleFlagBits);

/// @evtapi
/// @param outFlags
API_CALLABLE(GetBattleFlags2);

/// @evtapi
/// @param flags
/// @param mode
API_CALLABLE(SetBattleFlagBits2);

/// @evtapi
/// @param outState
API_CALLABLE(GetBattleState);

/// @evtapi
/// @param outTrigger
API_CALLABLE(GetEncounterTrigger);

/// @evtapi
API_CALLABLE(YieldTurn);

/// @evtapi
/// @param state
API_CALLABLE(WaitForState);

/// @evtapi
/// @param state
API_CALLABLE(SetBattleState);

/// @evtapi
/// @param cancelMode
API_CALLABLE(CancelEnemyTurn);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
