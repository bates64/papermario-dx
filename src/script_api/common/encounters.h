#ifndef _SCRIPT_API_COMMON_ENCOUNTERS_H_
#define _SCRIPT_API_COMMON_ENCOUNTERS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param flags
/// @param mode
API_CALLABLE(SetEncounterStatusFlags);

/// @evtapi
/// @param outResult
API_CALLABLE(IsStartingConversation);

/// @evtapi
/// @param demoBattleIndex
API_CALLABLE(LoadDemoBattle);

/// Creates the [NPC groups](/papermario-dx/world/npcs/) for the map. With `createMode` set to `true`, defeated
/// enemies stay gone until the player leaves the area. With `false`, they return after two other maps.
/// @evtapi
/// @param createMode
/// @param npcGroupList
API_CALLABLE(MakeNpcs);

/// @evtapi
/// @param npcID
API_CALLABLE(RemoveNpc);

/// @evtapi
/// @param npcID
API_CALLABLE(RemoveEncounter);

/// @evtapi
/// @param outBattleOutcome
API_CALLABLE(GetBattleOutcome);

/// @evtapi
/// @param outTrigger
API_CALLABLE(GetOwnerEncounterTrigger);

/// @evtapi
API_CALLABLE(DoNpcDefeat);

/// @evtapi
API_CALLABLE(StartBattle);

/// @evtapi
/// @param songID
API_CALLABLE(StartBattleWith);

/// @evtapi
/// @param songID
API_CALLABLE(StartBossBattle);

/// @evtapi
/// @param songID
API_CALLABLE(SetBattleMusic);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcAI);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcIdle);

/// @evtapi
/// @param npcID
API_CALLABLE(RestartNpcAI);

/// @evtapi
/// @param npcID
/// @param enabled
API_CALLABLE(EnableNpcAI);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(SetNpcAux);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcAux);

/// @evtapi
/// @param npcID
API_CALLABLE(RestartNpcAux);

/// @evtapi
/// @param npcID
/// @param enabled
API_CALLABLE(EnableNpcAux);

/// Registers the script that runs when the player talks to the NPC. Use `NPC_SELF` in the NPC initialization
/// script.
/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcInteract);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcHit);

/// @evtapi
/// @param npcID
/// @param script
API_CALLABLE(BindNpcDefeat);

/// @evtapi
/// @param index
/// @param value
API_CALLABLE(SetSelfVar);

/// @evtapi
/// @param index
/// @param outValue
API_CALLABLE(GetSelfVar);

/// @evtapi
/// @param npcID
/// @param index
/// @param value
API_CALLABLE(SetNpcVar);

/// @evtapi
/// @param npcID
/// @param index
/// @param outValue
API_CALLABLE(GetNpcVar);

/// @evtapi
/// @param rotX
/// @param rotY
/// @param rotZ
API_CALLABLE(SetSelfRotation);

/// @evtapi
/// @param flags
API_CALLABLE(SetSelfEnemyFlags);

/// @evtapi
/// @param flags
/// @param mode
API_CALLABLE(SetSelfEnemyFlagBits);

/// @evtapi
/// @param isActive
API_CALLABLE(EnemyEnableFirstStrike);

/// @evtapi
/// @param outNpcID
API_CALLABLE(GetSelfNpcID);

/// @evtapi
API_CALLABLE(ClearDefeatedEnemies);

/// @evtapi
/// @param outCount
API_CALLABLE(GetRemainingEnemyCount);

/// @evtapi
/// @param npcID
/// @param flags
/// @param mode
API_CALLABLE(SetEnemyFlagBits);

/// @evtapi
/// @param index
/// @param outAnimation
API_CALLABLE(GetSelfAnimationFromTable);

/// @evtapi
/// @param instigatorValue
API_CALLABLE(SetOwnerInstigatorValue);

/// @evtapi
API_CALLABLE(SetBattleAsScripted);

/// @evtapi
/// @param outHitTier
API_CALLABLE(GetEncounterTriggerHitTier);

/// @evtapi
/// @param outResult
API_CALLABLE(EnemyHasNoSpinReaction);

/// @evtapi
/// @param skipReaction
API_CALLABLE(OnPlayerFled);

/// @evtapi
/// @param npcID
/// @param tattleMsg
API_CALLABLE(SetTattleMessage);

/// @evtapi
API_CALLABLE(ShowMerleeCoinMessage);

/// @evtapi
API_CALLABLE(ShowMerleeRanOutMessage);

/// @evtapi
API_CALLABLE(FadeInMerlee);

/// @evtapi
API_CALLABLE(FadeOutMerlee);

/// @evtapi
API_CALLABLE(MerleeUpdateFX);

/// @evtapi
API_CALLABLE(MerleeStopFX);

/// @evtapi
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(PlayMerleeGatherFX);

/// @evtapi
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(PlayMerleeOrbFX);

/// @evtapi
/// @evtout LVar0 result
API_CALLABLE(HasMerleeCasts);

/// @evtapi
API_CALLABLE(OnDefeatEnemy);

/// @evtapi
API_CALLABLE(OnFleeBattleDrops);

extern EvtScript EnemyNpcHit;
extern EvtScript EnemyNpcDefeat;

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
