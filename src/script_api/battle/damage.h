#ifndef _SCRIPT_API_BATTLE_DAMAGE_H_
#define _SCRIPT_API_BATTLE_DAMAGE_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outElement
API_CALLABLE(GetLastElement);

/// @evtapi
/// @param damageSource
API_CALLABLE(SetDamageSource);

/// @evtapi
/// @param outDamageSource
API_CALLABLE(GetDamageSource);

/// @evtapi
/// @param damageAmount
/// @param event
API_CALLABLE(DispatchDamageEventPlayer);

/// Writes the most recent event for this actor to `outEvent`. Use in the script registered with
/// [`BindHandleEvent`].
/// @evtapi
/// @param actorID
/// @param outEvent
API_CALLABLE(GetLastEvent);

/// Applies damage to the target. Pass a [status effect](/papermario-dx/battles/status-effects/#applying-a-status)
/// or `0` for `debuffType`. Check for a dodge first with [`EnemyTestTarget`].
/// @evtapi
/// @param actorID
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(EnemyDamageTarget);

/// @evtapi
/// @param actorID
/// @param outResult
API_CALLABLE(EnemyFollowupAfflictTarget);

/// Checks for [misses, dodges, and immunity](/papermario-dx/battles/actors/attacks/#testing-the-target) without
/// dealing damage. Use [`EnemyDamageTarget`] at impact.
/// @evtapi
/// @param actorID
/// @param outResult
/// @param damageType
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(EnemyTestTarget);

/// @evtapi
/// @param actorID
/// @param damageAmount
/// @param event
API_CALLABLE(DispatchDamageEvent);

/// @evtapi
/// @param actorID
/// @param event
API_CALLABLE(DispatchEvent);

/// @evtapi
/// @param actorID
/// @param outValue
API_CALLABLE(GetInstigatorValue);

/// @evtapi
/// @param actorID
/// @param outDamage
API_CALLABLE(GetLastDamage);

/// @evtapi
/// @evtout LVar0 intensity
API_CALLABLE(GetDamageIntensity);

/// @evtapi
/// @param event
API_CALLABLE(DispatchEventPlayer);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
