#ifndef _SCRIPT_API_BATTLE_TRANSFORMS_H_
#define _SCRIPT_API_BATTLE_TRANSFORMS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outValue
API_CALLABLE(MultiplyByActorScale);

/// @evtapi
/// @param outX
/// @param outY
API_CALLABLE(MultiplyVec2ByActorScale);

/// @evtapi
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(MultiplyVec3ByActorScale);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetActorPos);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartPos);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetHomePos);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetActorPos);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPartPos);

/// @evtapi
/// @param actorID
/// @param yaw
API_CALLABLE(SetActorYaw);

/// @evtapi
/// @param actorID
/// @param outYaw
API_CALLABLE(GetActorYaw);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param yaw
API_CALLABLE(SetPartYaw);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outYaw
API_CALLABLE(GetPartYaw);

/// @evtapi
/// @param actorID
/// @param dx
/// @param dy
/// @param dz
API_CALLABLE(AddActorPos);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetActorDispOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartDispOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPartDispOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param dx
/// @param dy
/// @param dz
API_CALLABLE(AddPartDispOffset);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetActorRotation);

/// @evtapi
/// @param actorID
/// @param dx
/// @param dy
/// @param dz
API_CALLABLE(SetActorRotationOffset);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetActorRotation);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPartRotation);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param dx
/// @param dy
/// @param dz
API_CALLABLE(SetPartRotationOffset);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartRotation);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetActorScale);

/// @evtapi
/// @param actorID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetActorScaleModifier);

/// @evtapi
/// @param actorID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetActorScale);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPartScale);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartScale);

/// @evtapi
/// @param actorID
/// @param sizeX
/// @param sizeY
API_CALLABLE(SetActorSize);

/// @evtapi
/// @param actorID
/// @param outSizeX
/// @param outSizeY
API_CALLABLE(GetActorSize);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param sizeX
/// @param sizeY
API_CALLABLE(SetPartSize);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
