#ifndef _SCRIPT_API_BATTLE_TARGETING_H_
#define _SCRIPT_API_BATTLE_TARGETING_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param actorID
/// @param index
API_CALLABLE(SetGoalToIndex);

/// @evtapi
/// @param actorID
/// @param outIndex
API_CALLABLE(GetIndexFromPos);

/// @evtapi
/// @param actorID
/// @param outIndex
API_CALLABLE(GetIndexFromHome);

/// @evtapi
/// @param actorID
/// @param targetSelectionFlags
/// @param outCount
API_CALLABLE(CountTargets);

/// @evtapi
/// @param actorID
API_CALLABLE(SetGoalToTarget);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(SetPartGoalToTarget);

/// @evtapi
/// @param actorID
API_CALLABLE(SetGoalToFirstTarget);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartTarget);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param offsetX
/// @param offsetY
API_CALLABLE(SetEnemyTargetOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
API_CALLABLE(SetPartTargetFlags);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
/// @param mode
API_CALLABLE(SetPartTargetFlagBits);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outFlags
API_CALLABLE(GetPartTargetFlags);

/// @evtapi
/// @param targetSelectionFlags
API_CALLABLE(CreateCurrentPosTargetList);

/// @evtapi
/// @param targetSelectionFlags
API_CALLABLE(CreateHomeTargetList);

/// @evtapi
API_CALLABLE(InitTargetIterator);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(SetOwnerTarget);

/// @evtapi
/// @param mode
/// @param outResult
API_CALLABLE(ChooseNextTarget);

/// @evtapi
/// @param outLength
API_CALLABLE(GetTargetListLength);

/// @evtapi
/// @param outActorID
/// @param outPartIndex
API_CALLABLE(GetOwnerTarget);

/// @evtapi
/// @param outTargetID
/// @param outTargetPart
API_CALLABLE(func_8026E914);

/// @evtapi
/// @param attackerID
/// @param defenderID
API_CALLABLE(SetTargetActor);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param offsetX
/// @param offsetY
API_CALLABLE(SetTargetOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param offsetX
/// @param offsetY
API_CALLABLE(SetProjectileTargetOffset);

/// @evtapi
/// @param actorID
/// @param homeIndex
/// @param outTargetIndex
API_CALLABLE(MakeOwnerTargetIndex);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param targetPriorityOffset
API_CALLABLE(SetTargetPriorityOffset);

/// @evtapi
/// @param actorID
/// @param outFlags
API_CALLABLE(func_8026F1A0);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
