#ifndef _SCRIPT_API_COMMON_NPCS_H_
#define _SCRIPT_API_COMMON_NPCS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param npcID
/// @param initialAnim
API_CALLABLE(CreateNpc);

/// @evtapi
/// @param npcID
API_CALLABLE(DeleteNpc);

/// @evtapi
/// @param npcID
/// @param outPointer
API_CALLABLE(GetNpcPointer);

/// @evtapi
/// @param npcID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetNpcPos);

/// @evtapi
/// @param npcID
/// @param rX
/// @param rY
/// @param rZ
API_CALLABLE(SetNpcRotation);

/// @evtapi
/// @param npcID
/// @param pivotY
API_CALLABLE(SetNpcRotationPivot);

/// @evtapi
/// @param npcID
/// @param sX
/// @param sY
/// @param sZ
API_CALLABLE(SetNpcScale);

/// @evtapi
/// @param npcID
/// @param height
/// @param radius
API_CALLABLE(SetNpcCollisionSize);

/// @evtapi
/// @param npcID
/// @param speed
API_CALLABLE(SetNpcSpeed);

/// @evtapi
/// @param npcID
/// @param jumpScale
API_CALLABLE(SetNpcJumpscale);

/// @evtapi
/// @param npcID
/// @param animation
API_CALLABLE(SetNpcAnimation);

/// @evtapi
/// @param npcID
/// @param outAnimation
API_CALLABLE(GetNpcAnimation);

/// @evtapi
/// @param npcID
/// @param animationSpeed
API_CALLABLE(SetNpcAnimationSpeed);

/// @evtapi
/// @param npcID
/// @param goalX
/// @param goalZ
/// @param time
API_CALLABLE(NpcMoveTo);

/// @evtapi
/// @param npcID
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param duration
API_CALLABLE(NpcJump0);

/// @evtapi
/// @param npcID
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param duration
API_CALLABLE(NpcJump1);

/// @evtapi
/// @param npcID
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param duration
/// @param arcAmplitude
/// @param easing
API_CALLABLE(NpcFlyTo);

/// @evtapi
/// @param npcID
/// @param outYaw
API_CALLABLE(GetNpcYaw);

/// @evtapi
/// @param npcID
/// @param angle
API_CALLABLE(SetNpcYaw);

/// @evtapi
/// @param npcID
/// @param goalAngle
/// @param time
API_CALLABLE(InterpNpcYaw);

/// @evtapi
/// @param npcID
/// @param duration
API_CALLABLE(NpcFacePlayer);

/// @evtapi
/// @param turningNpcID
/// @param targetNpcID
/// @param duration
API_CALLABLE(NpcFaceNpc);

/// @evtapi
/// @param npcID
/// @param flags
/// @param mode
API_CALLABLE(SetNpcFlagBits);

/// @evtapi
/// @param npcID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetNpcPos);

/// @evtapi
/// @param npcID
/// @param channel
API_CALLABLE(SetNpcCollisionChannel);

/// @evtapi
/// @param npcID
/// @param animID
API_CALLABLE(SetNpcSprite);

/// @evtapi
/// @param npcID
/// @param enabled
API_CALLABLE(EnableNpcShadow);

/// @evtapi
/// @param npcID
/// @param enabled
API_CALLABLE(EnableNpcBlur);

/// @evtapi
/// @param npcID
API_CALLABLE(NpcSetHomePosToCurrent);

/// @evtapi
/// @param npcID
/// @param imgfxType
/// @param param2
/// @param param3
/// @param param4
/// @param param5
API_CALLABLE(SetNpcImgFXParams);

/// @evtapi
/// @param npcID
/// @param flags
API_CALLABLE(SetNpcImgFXFlags);

/// @evtapi
/// @param npcID
/// @param paletteSwapMode
API_CALLABLE(SetNpcPaletteSwapMode);

/// @evtapi
/// @param npcID
/// @param palIndexA
/// @param palIndexB
/// @param timeHoldA
/// @param timeAB
API_CALLABLE(SetNpcPaletteSwapLower);

/// @evtapi
/// @param npcID
/// @param palIndexA
/// @param palIndexB
/// @param timeHoldA
/// @param timeAB
/// @param timeHoldB
/// @param timeBA
/// @param palIndexC
/// @param palIndexD
API_CALLABLE(SetNpcPaletteSwapping);

/// @evtapi
/// @param npcID
/// @param index
/// @param npcDecoration
API_CALLABLE(SetNpcDecoration);

/// @evtapi
/// @param npcID
/// @param renderMode
API_CALLABLE(SetNpcRenderMode);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
