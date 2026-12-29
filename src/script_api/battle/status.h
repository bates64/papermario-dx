#ifndef _SCRIPT_API_BATTLE_STATUS_H_
#define _SCRIPT_API_BATTLE_STATUS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outDamage
API_CALLABLE(ApplyShrinkFromOwner);

/// Writes the [active status flags](/papermario-dx/battles/status-effects/#active-effects-and-recovery) to
/// `outFlags`. Test individual bits with [`IfFlag`].
/// @evtapi
/// @param actorID
/// @param outFlags
API_CALLABLE(GetStatusFlags);

/// @evtapi
/// @param buffsFlags
API_CALLABLE(RemovePlayerBuffs);

/// @evtapi
/// @param actorID
/// @param outValue
API_CALLABLE(GetActorAttackBoost);

/// @evtapi
/// @param actorID
/// @param outValue
API_CALLABLE(GetActorDefenseBoost);

/// @evtapi
/// @param actorID
/// @param amount
API_CALLABLE(BoostAttack);

/// @evtapi
/// @param actorID
/// @param amount
API_CALLABLE(BoostDefense);

/// @evtapi
/// @param actorID
/// @param duration
API_CALLABLE(VanishActor);

/// @evtapi
/// @param actorID
/// @param duration
API_CALLABLE(ElectrifyActor);

/// @evtapi
/// @param actorID
/// @param amount
/// @param plural
API_CALLABLE(HealActor);

/// @evtapi
API_CALLABLE(WaitForBuffDone);

/// @evtapi
/// @param sourceActorID
/// @param targetActorID
API_CALLABLE(CopyBuffs);

/// Replaces the [status resistance and duration
/// table](/papermario-dx/battles/status-effects/#resistance-and-duration) for the entire actor.
/// @evtapi
/// @param actorID
/// @param statusTablePtr
API_CALLABLE(SetStatusTable);

/// @evtapi
/// @param actorID
/// @param status
/// @param duration
API_CALLABLE(AfflictActor);

/// @evtapi
/// @param actorID
/// @param outResult
API_CALLABLE(WasStatusInflicted);

/// @evtapi
/// @param sourceActorID
/// @param targetActorID
API_CALLABLE(CopyStatusEffects);

/// @evtapi
/// @param actorID
API_CALLABLE(ClearStatusEffects);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
