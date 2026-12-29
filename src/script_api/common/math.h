#ifndef _SCRIPT_API_COMMON_MATH_H_
#define _SCRIPT_API_COMMON_MATH_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @deprecated Use [`Lerp`] and [`EndLerp`].
/// @param start
/// @param end
/// @param duration
/// @param easing
API_CALLABLE(MakeLerp);

/// @evtapi
/// @deprecated Use [`Lerp`] and [`EndLerp`].
/// @evtout LVar0 currentValue
/// @evtout LVar1 done
API_CALLABLE(UpdateLerp);

/// Computes a cosine interpolation between `min` and `max` using the current value of `time`.
/// The caller owns and advances `time`; this only reads it, except that `onlyOnce` clamps
/// `time` to `duration` after the interpolation completes.
///
/// `phaseOffset` is measured in degrees.
/// @evtapi
/// @param time
/// @param outValue
/// @param min
/// @param max
/// @param duration
/// @param onlyOnce
/// @param phaseOffset
API_CALLABLE(CosInterpMinMax);

/// Writes a random integer in the inclusive range `[0, max]` to `outValue`.
/// Negative `max` values are treated as their absolute value.
/// @evtapi
/// @param max
/// @param outValue
API_CALLABLE(RandInt);

/// Writes a random integer in the inclusive range `[min, max]` to `outValue`.
/// @evtapi
/// @param min
/// @param max
/// @param outValue
API_CALLABLE(RandRange);

/// @evtapi
/// @param npcID_A
/// @param npcID_B
/// @param outAngle
API_CALLABLE(GetAngleBetweenNPCs);

/// @evtapi
/// @param npcID
/// @param outAngle
API_CALLABLE(GetAngleToNPC);

/// @evtapi
/// @param npcID
/// @param outAngle
API_CALLABLE(GetAngleToPlayer);

/// @evtapi
/// @param outX
/// @param outZ
/// @param radius
/// @param angle
API_CALLABLE(AddVectorPolar);

/// @evtapi
/// @param time
/// @param VectorList
/// @param numVectors
/// @param easing
/// See [`GetNextPathPos`].
API_CALLABLE(LoadPath);

/// @evtapi
/// @param none
/// @evtout LVar0 done
/// @evtout LVar1 posX
/// @evtout LVar2 posY
/// @evtout LVar3 posZ
/// See [`LoadPath`].
API_CALLABLE(GetNextPathPos);

/// Calculates a clockwise yaw angle from (x1, z1) to (x2, z2) in the XZ plane.
///
/// Angle convention:
///   0   = -Z direction
///   90  = +X direction
///   180 = +Z direction
///   270 = -X direction
///
/// @evtapi
/// @param outAngle
/// @param x1
/// @param z1
/// @param x2
/// @param z2
API_CALLABLE(GetAngleBetweenPoints);

API_CALLABLE(GetFloatAngleClamped);

/// Calculates a counter-clockwise rotation angle from (x1, z1) to (x2, z2) in the XZ plane.
///
/// Angle convention:
///   0   = +Z direction
///   90  = -X direction
///   180 = -Z direction
///   270 = +X direction
///
/// If the start and end points are identical, `outAngle` is left unchanged.
/// `outAngle` only supports integer values.
///
/// @evtapi
/// @param outAngle
/// @param x1
/// @param z1
/// @param x2
/// @param z2
API_CALLABLE(CalcActorRotation);

/// @evtapi
/// @param outDist
/// @param x1
/// @param y1
/// @param x2
/// @param y2
API_CALLABLE(GetDist2D);

/// @evtapi
/// @param angle
API_CALLABLE(ClampAngleInt);

/// @evtapi
/// @param angle
API_CALLABLE(ClampAngleFloat);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
