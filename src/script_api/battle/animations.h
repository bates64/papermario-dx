#ifndef _SCRIPT_API_BATTLE_ANIMATIONS_H_
#define _SCRIPT_API_BATTLE_ANIMATIONS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Plays a [sprite animation](/papermario-dx/graphics/sprite-animations/) on one actor part.
/// @evtapi
/// @param actorID
/// @param partIndex
/// @param animID
API_CALLABLE(SetAnimation);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outAnimID
API_CALLABLE(GetAnimation);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param rate
API_CALLABLE(SetAnimationRate);

/// @evtapi
/// @param actorID
/// @param useIdle
API_CALLABLE(UseIdleAnimation);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param idleAnimsPtr
API_CALLABLE(SetIdleAnimations);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outNotify
API_CALLABLE(GetPartAnimNotify);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
