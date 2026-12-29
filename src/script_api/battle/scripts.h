#ifndef _SCRIPT_API_BATTLE_SCRIPTS_H_
#define _SCRIPT_API_BATTLE_SCRIPTS_H_

#include "common_structs.h"
#include "script_api/macros.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Registers the [attack script](/papermario-dx/battles/actors/attacks/) that runs when this actor takes a turn.
/// @evtapi
/// @param actorID
/// @param script
API_CALLABLE(BindTakeTurn);

/// @evtapi
/// @param actorID
API_CALLABLE(PauseTakeTurn);

/// @evtapi
/// @param actorID
API_CALLABLE(ResumeTakeTurn);

/// Registers the script that controls movement between turns. Use [`EnableIdleScript`] to pause or resume it.
/// @evtapi
/// @param actorID
/// @param script
API_CALLABLE(BindIdle);

/// @evtapi
/// @param actorID
/// @param mode
API_CALLABLE(EnableIdleScript);

/// Registers the [event handler](/papermario-dx/battles/actors/handling-events/) for hits, defeat, and other
/// reactions. Read the event with [`GetLastEvent`].
/// @evtapi
/// @param actorID
/// @param script
API_CALLABLE(BindHandleEvent);

/// @evtapi
/// @param actorID
/// @param script
API_CALLABLE(BindHandlePhase);

/// @evtapi
/// @param actor
/// @param symbolName
/// @param outResult
///
/// Checks whether the given actor's overlay exports a symbol with the given name.
///
/// For example, this will exec an exported `EVS_OnHit` script on `ACTOR_ENEMY0` if it has one:
/// ```
/// Call(DoesActorExport, ACTOR_ENEMY0, "EVS_OnHit", LVar0)
/// IfTrue(LVar0)
///     ExecOnActor(ACTOR_ENEMY0, "EVS_OnHit")
/// EndIf
/// ```
API_CALLABLE(DoesActorExport);

/// Runs an EVT script exported by the given actor's overlay, as that actor,
/// without waiting for it to finish.
#define ExecOnActor(actor, scriptName) Call(ExecOnActor_impl, actor, (Bytecode)(scriptName))
API_CALLABLE(ExecOnActor_impl);

/// Runs an EVT script exported by the given actor's overlay, as that actor,
/// and waits for it to finish.
#define ExecWaitOnActor(actor, scriptName) Call(ExecWaitOnActor_impl, actor, (Bytecode)(scriptName))
API_CALLABLE(ExecWaitOnActor_impl);

/// @evtapi
API_CALLABLE(LoadMoveScript);

extern EvtScript EVS_ExecuteMarioAction;
extern EvtScript EVS_ExecutePeachAction;
extern EvtScript EVS_StartDefend;
extern EvtScript EVS_RunAwayStart;
extern EvtScript EVS_RunAwayFail;
extern EvtScript EVS_Unused_EatItem;
extern EvtScript EVS_Unused_DrinkItem;
extern EvtScript EVS_UseLifeShroom;
extern EvtScript EVS_MerleeRunOut;
extern EvtScript EVS_MerleeAttackBonus;
extern EvtScript EVS_MerleeDefenseBonus;
extern EvtScript EVS_MerleeExpBonus;
extern EvtScript EVS_ApplyDizzyAttack;
extern EvtScript EVS_UseMystery;
extern EvtScript EVS_PlaySleepHitFX;
extern EvtScript EVS_PlayDizzyHitFX;
extern EvtScript EVS_PlayParalyzeHitFX;
extern EvtScript EVS_PlayPoisonHitFX;
extern EvtScript EVS_PlayStopHitFX;
extern EvtScript EVS_PlayFreezeHitFX;
extern EvtScript EVS_PlayShrinkHitFX;
extern EvtScript EVS_ForceNextTarget;

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
