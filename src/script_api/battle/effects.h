#ifndef _SCRIPT_API_BATTLE_EFFECTS_H_
#define _SCRIPT_API_BATTLE_EFFECTS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outStatus
/// @param typeFlag
/// @param chance
/// @param duration
API_CALLABLE(MakeStatusField);

/// @evtapi
/// @param x
/// @param y
/// @param z
/// @param amount
API_CALLABLE(SpawnRecoverHeartFX);

/// @evtapi
/// @param x
/// @param y
/// @param z
/// @param amount
API_CALLABLE(SpawnRecoverFlowerFX);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param palAdjustment
API_CALLABLE(SetActorPaletteEffect);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param decorationIndex
/// @param decorationType
API_CALLABLE(AddActorDecoration);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param decorationIndex
API_CALLABLE(RemoveActorDecoration);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param decorationIndex
/// @param data0
/// @param data1
/// @param data2
/// @param data3
API_CALLABLE(ModifyActorDecoration);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param alpha
API_CALLABLE(SetPartAlpha);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(CreatePartShadow);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(RemovePartShadow);

/// @evtapi
/// @param actorID
API_CALLABLE(ShowShockEffect);

/// @evtapi
/// @param enabled
API_CALLABLE(EnablePlayerBlur);

/// @evtapi
/// @param actorID
/// @param enabled
API_CALLABLE(EnableActorBlur);

/// @evtapi
/// @param actorID
/// @param enabled
API_CALLABLE(EnableActorGlow);

/// @evtapi
/// @param effectPtr
/// @param x
/// @param y
/// @param z
API_CALLABLE(AddEffectOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param enable
API_CALLABLE(EnableActorPaletteEffects);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param blendPalA
/// @param blendPalB
/// @param timeHoldA
/// @param timeAtoB
/// @param timeHoldB
/// @param timeBtoA
/// @param unused1
/// @param unused2
API_CALLABLE(SetActorPaletteSwapParams);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
