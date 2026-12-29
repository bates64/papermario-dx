#ifndef _SCRIPT_API_COMMON_EFFECTS_H_
#define _SCRIPT_API_COMMON_EFFECTS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
API_CALLABLE(FadeBackgroundDarken);

/// @evtapi
API_CALLABLE(FadeBackgroundLighten);

/// @evtapi
/// @param value
API_CALLABLE(EnableScreenMotionBlur);

/// @evtapi
API_CALLABLE(DisableScreenMotionBlur);

/// @evtapi
/// @param x
/// @param y
/// @param z
/// @param amount
API_CALLABLE(ShowStartRecoveryShimmer);

/// @evtapi
/// @param x
/// @param y
/// @param z
/// @param amount
API_CALLABLE(ShowRecoveryShimmer);

/// @evtapi
/// @param posX
/// @param posY
/// @param posZ
/// @param angle
/// @param magnitude
/// @param duration
API_CALLABLE(func_802D7690);

/// @evtapi
/// @param npcID
/// @param emote
/// @param up
/// @param left
/// @param duration
/// @param useNpcPosAndSize
/// @param dX
/// @param dY
/// @param dZ
/// @param radius
API_CALLABLE(ShowEmote);

/// @evtapi
/// @param effectPtr
API_CALLABLE(RemoveEffect);

/// @evtapi
/// @param effectPtr
API_CALLABLE(DismissEffect);

/// @evtapi
/// @param effectPtr
API_CALLABLE(DismissItemOutline);

/// `direction`: see `SunFXDir`.
/// @evtapi
/// @param direction
API_CALLABLE(SpawnSunEffect);

/// @evtapi
API_CALLABLE(InterpMotionBlurParams);

/// @evtapi
/// @param type
/// @param centerX0
/// @param centerY0
/// @param centerX1
/// @param centerY1
/// @param amount
/// @param duration
API_CALLABLE(SetMotionBlurParams);

/// @evtapi
/// @param npcID
/// @param type
/// @param pitch
/// @param emoterType
/// @param posX
/// @param posY
/// @param posZ
/// @param radius
/// @param duration
API_CALLABLE(ShowSweat);

/// @evtapi
/// @param npcID
/// @param type
/// @param pitch
/// @param emoterType
/// @param posX
/// @param posY
/// @param posZ
/// @param radius
/// @param outEffectPtr
API_CALLABLE(ShowSleepBubble);

/// @evtapi
/// @param effectPtr
/// @param timeLeft
API_CALLABLE(SetSleepBubbleTimeLeft);

// Undocumented because [PlayEffect] should be used instead
API_CALLABLE(PlayEffect_impl);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
