#ifndef _SCRIPT_API_BATTLE_VARIABLES_H_
#define _SCRIPT_API_BATTLE_VARIABLES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Reads a slot written by [`SetActorVar`]. Slot indices range from `0` to `15`.
/// @evtapi
/// @param actorID
/// @param varIndex
/// @param outValue
API_CALLABLE(GetActorVar);

/// Stores an integer in an [actor variable](/papermario-dx/battles/actors/actor-variables/). The value persists
/// across scripts and turns until the actor leaves battle.
/// @evtapi
/// @param actorID
/// @param varIndex
/// @param value
API_CALLABLE(SetActorVar);

/// @evtapi
/// @param actorID
/// @param varIndex
/// @param amount
API_CALLABLE(AddActorVar);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param varIndex
/// @param outValue
API_CALLABLE(GetPartMovementVar);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param varIndex
/// @param value
API_CALLABLE(SetPartMovementVar);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param varIndex
/// @param amount
API_CALLABLE(AddPartMovementVar);

/// @evtapi
/// @param index
/// @param value
API_CALLABLE(SetBattleVar);

/// @evtapi
/// @param index
/// @param outValue
API_CALLABLE(GetBattleVar);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
