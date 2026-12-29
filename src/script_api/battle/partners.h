#ifndef _SCRIPT_API_BATTLE_PARTNERS_H_
#define _SCRIPT_API_BATTLE_PARTNERS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(PartnerDamageEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param status
/// @param statusChance
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(PartnerAfflictEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param powerBounceCounter
/// @param flagsModifier
API_CALLABLE(PartnerPowerBounceEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(PartnerTestEnemy);

/// @evtapi
API_CALLABLE(DeletePartner);

/// @evtapi
API_CALLABLE(PartnerYieldTurn); ///< YieldTurn copy

/// @evtapi
/// @param outQuality
API_CALLABLE(GetPartnerActionQuality);

extern EvtScript EVS_Partner_RunAway;
extern EvtScript EVS_Partner_SpikeContact;
extern EvtScript EVS_Partner_BombetteSpikeContact;
extern EvtScript EVS_Partner_BurnContact;
extern EvtScript EVS_Partner_Recover;
extern EvtScript EVS_Partner_ShockHit;
extern EvtScript EVS_Partner_BurnHit;
extern EvtScript EVS_Partner_Hit;
extern EvtScript EVS_Partner_Drop;
extern EvtScript EVS_Partner_NoDamageHit;
extern EvtScript EVS_Partner_LakilesterHit;
extern EvtScript EVS_Partner_Celebrate;

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
