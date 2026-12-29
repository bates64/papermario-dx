#ifndef _SCRIPT_API_BATTLE_ACTORS_H_
#define _SCRIPT_API_BATTLE_ACTORS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param actorID
/// @param flags
API_CALLABLE(SetActorFlags);

/// @evtapi
/// @param actorID
/// @param flags
/// @param mode
API_CALLABLE(SetActorFlagBits);

/// @evtapi
/// @param actorID
/// @param outFlags
API_CALLABLE(GetActorFlags);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
API_CALLABLE(SetPartFlags);

/// Sets the selected [part flags](/papermario-dx/battles/actors/parts/#part-flags) when `mode` is `true` and clears
/// them when `false`. Other flags stay unchanged.
/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
/// @param mode
API_CALLABLE(SetPartFlagBits);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outFlags
API_CALLABLE(GetPartFlags);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
API_CALLABLE(SetPartEventFlags);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param flags
/// @param mode
API_CALLABLE(SetPartEventBits);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outFlags
API_CALLABLE(GetPartEventFlags);

/// [Summons only the first actor](/papermario-dx/battles/actors/summoning-actors/) in the formation. Pass `true`
/// for `priority` to put the new actor last in the turn order.
/// @evtapi
/// @param formationPtr
/// @param priority
/// @evtout LVar0 newActorID
API_CALLABLE(SummonEnemy);

/// @evtapi
/// @param outActorID
API_CALLABLE(GetOwnerID);

/// @evtapi
/// @param actorID
API_CALLABLE(SetOwnerID);

/// @evtapi
/// @param actorID
/// @param outExists
API_CALLABLE(ActorExists);

/// @evtapi
/// @param actorID
/// @param actorType
API_CALLABLE(SetActorType);

/// @evtapi
/// @param actorID
/// @param newHP
API_CALLABLE(SetEnemyHP);

/// @evtapi
/// @param actorID
/// @param outHP
API_CALLABLE(GetActorHP);

/// @evtapi
/// @param actorID
/// @param outMaxHP
API_CALLABLE(GetEnemyMaxHP);

/// @evtapi
/// @param actorID
API_CALLABLE(RemoveActor);

/// @evtapi
/// @param actorID
API_CALLABLE(DropStarPoints);

/// Replaces the [elemental defense table](/papermario-dx/battles/elemental-attacks/#defense-tables) for one part.
/// @evtapi
/// @param actorID
/// @param partIndex
/// @param defenseTablePtr
API_CALLABLE(SetDefenseTable);

/// @evtapi
/// @param actorID
/// @param outType
API_CALLABLE(GetOriginalActorType);

/// @evtapi
/// @param actorID
/// @param outType
API_CALLABLE(GetCurrentActorType);

/// @evtapi
/// @param actorID
/// @param outLevel
API_CALLABLE(GetActorLevel);

extern EvtScript EVS_Enemy_Hit;
extern EvtScript EVS_Enemy_HopToPos;
extern EvtScript EVS_Enemy_BurnHit;
extern EvtScript EVS_Enemy_ShockHit;
extern EvtScript EVS_Enemy_ShockHit_Impl;
extern EvtScript EVS_Enemy_NoDamageHit;
extern EvtScript EVS_Enemy_Death;
extern EvtScript EVS_Enemy_DeathWithoutRemove;
extern EvtScript EVS_Enemy_ScareAway;
extern EvtScript EVS_Enemy_SpinSmashHit;
extern EvtScript EVS_Enemy_FlipBackUp;
extern EvtScript EVS_Enemy_Knockback;
extern EvtScript EVS_Enemy_ReturnHome;
extern EvtScript EVS_Enemy_Recover;
extern EvtScript EVS_Enemy_HopHome;
extern EvtScript EVS_Enemy_AirLift;
extern EvtScript EVS_Enemy_BlowAway;

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
