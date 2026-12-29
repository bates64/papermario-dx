#ifndef _SCRIPT_API_BATTLE_PLAYER_H_
#define _SCRIPT_API_BATTLE_PLAYER_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// Adds HP immediately, capped at the player's maximum HP.
/// @param amount
API_CALLABLE(AddHP);

/// @evtapi
/// Adds FP immediately, capped at the player's maximum FP.
/// @param amount
API_CALLABLE(AddFP);

/// @evtapi
API_CALLABLE(IncrementPlayerHP);

/// @evtapi
API_CALLABLE(IncrementPlayerFP);

/// @evtapi
/// @param starPowersMask
API_CALLABLE(SetEnabledStarPowers);

/// @evtapi
/// @param outActorID
API_CALLABLE(GetPlayerActorID);

/// @evtapi
/// @param outJumpCharge
/// @param outHammerCharge
API_CALLABLE(GetJumpHammerCharge);

/// @evtapi
/// @param moveTime
API_CALLABLE(PlayerFallToGoal);

/// @evtapi
API_CALLABLE(PlayerLandJump);

/// @evtapi
/// @param moveTime
API_CALLABLE(PlayerRunToGoal);

/// @evtapi
/// @param moveTime
/// @param outSkipped
API_CALLABLE(CancelablePlayerRunToGoal);

/// @evtapi
/// @param outValue
API_CALLABLE(GetPlayerHP);

/// @evtapi
/// Returns the player's current HP as an integer percentage of maximum HP.
/// @param outPercent
API_CALLABLE(GetPlayerHpPercent);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(PlayerDamageEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param powerBounceCounter
/// @param flagsModifier
API_CALLABLE(PlayerPowerBounceEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param suppressEventFlags
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(PlayerTestEnemy);

/// @evtapi
/// @param moveTime
/// @param moveArcAmplitude
API_CALLABLE(PlayerBasicJumpToGoal);

/// @evtapi
/// @param moveTime
/// @param moveArcAmplitude
API_CALLABLE(PlayerSuperJumpToGoal);

/// @evtapi
/// @param moveTime
/// @param moveArcAmplitude
API_CALLABLE(PlayerUltraJumpToGoal);

/// @evtapi
/// @param outQuality
API_CALLABLE(GetPlayerActionQuality);

/// @evtapi
/// @evtout LVar0 starPowerScript
/// @evtout LVar1 success
API_CALLABLE(LoadStarPowerScript);

/// @evtapi
API_CALLABLE(PlayerYieldTurn);

/// @evtapi
/// @param moveTime
/// @param moveArcAmplitude
/// @param landingBehavior
API_CALLABLE(PlayerHopToGoal);

/// @evtapi
/// @evtout LVar0 result
API_CALLABLE(HasMerleeCastsLeft);

extern EvtScript EVS_Mario_HandlePhase;
extern EvtScript EVS_Peach_HandlePhase;
extern EvtScript EVS_Player_HandleEvent;
extern EvtScript EVS_PlayerFirstStrike;
extern EvtScript EVS_PlayerDies;
extern EvtScript EVS_PlayerHappy;
extern EvtScript EVS_PlayerRegainAbility;

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
