#ifndef _SCRIPT_API_BATTLE_MOVEMENT_H_
#define _SCRIPT_API_BATTLE_MOVEMENT_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param actorID
API_CALLABLE(SetGoalToHome);

/// @evtapi
/// @param actorID
API_CALLABLE(SetIdleGoalToHome);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(ForceHomePos);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetHomePos);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetGoalPos);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetIdleGoal);

/// @evtapi
/// @param actorID
/// @param dx
/// @param dy
/// @param dz
API_CALLABLE(AddGoalPos);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetGoalPos);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetIdleGoal);

/// @evtapi
/// @param actorID
/// @param jumpScale
API_CALLABLE(SetActorJumpGravity);

/// @evtapi
/// @param actorID
/// @param jumpScale
API_CALLABLE(SetActorIdleJumpGravity);

/// @evtapi
/// @param actorID
/// @param moveSpeed
API_CALLABLE(SetActorSpeed);

/// @evtapi
/// @param actorID
/// @param moveSpeed
API_CALLABLE(SetActorIdleSpeed);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param jumpScale
API_CALLABLE(SetPartJumpGravity);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param moveSpeed
API_CALLABLE(SetPartMoveSpeed);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param jumpRise
/// @param jumpFall
/// @param jumpLand
API_CALLABLE(SetJumpAnimations);

/// @evtapi
/// @param actorID
/// @param outDist
API_CALLABLE(GetDistanceToGoal);

/// @evtapi
/// @param actorID
/// @param moveTime
/// @param useJumpAnims
/// @param makeDustEffects
/// @param playJumpSounds
API_CALLABLE(JumpToGoal);

/// @evtapi
/// @param actorID
/// @param moveTime
/// @param useJumpAnims
/// @param makeDustEffects
API_CALLABLE(IdleJumpToGoal);

/// @evtapi
/// @param actorID
/// @param moveTime
/// @param bounceDivisor
API_CALLABLE(JumpWithBounce);

/// @evtapi
/// @param actorID
API_CALLABLE(LandJump);

/// @evtapi
/// @param actorID
/// @param moveTime
API_CALLABLE(FallToGoal);

/// @evtapi
/// @param actorID
/// @param moveTime
/// @param moveArcAmplitude
API_CALLABLE(RunToGoal);

/// @evtapi
/// @param actorID
/// @param moveTime
API_CALLABLE(IdleRunToGoal);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
/// @param moveTime
/// @param dustFlag
API_CALLABLE(JumpPartTo);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
/// @param moveTime
API_CALLABLE(FallPartTo);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(LandJumpPart);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
/// @param drawDustEffects
API_CALLABLE(RunPartTo);

/// @evtapi
/// @param actorID
/// @param duration
/// @param arcHeight
/// @param easing
API_CALLABLE(FlyToGoal);

/// @evtapi
/// @param actorID
/// @param duration
/// @param arcHeight
/// @param easing
API_CALLABLE(IdleFlyToGoal);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
/// @param duration
/// @param arcHeight
/// @param easing
API_CALLABLE(FlyPartTo);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
