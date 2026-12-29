#ifndef _SCRIPT_API_BATTLE_CAMERA_H_
#define _SCRIPT_API_BATTLE_CAMERA_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param presetIndex
API_CALLABLE(UseBattleCamPreset);

/// @evtapi
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetBattleCamTarget);

/// @evtapi
/// @param offsetY
API_CALLABLE(SetBattleCamOffsetY);

/// @evtapi
/// @param offsetY
API_CALLABLE(AddBattleCamOffsetY);

/// @evtapi
/// @param yaw
API_CALLABLE(SetBattleCamYaw);

/// @evtapi
/// @param actorID
API_CALLABLE(BattleCamTargetActor);

/// @evtapi
/// @param duration
API_CALLABLE(MoveBattleCamOver);

/// @evtapi
/// @param dist
API_CALLABLE(SetBattleCamDist);

/// @evtapi
/// @param dist
API_CALLABLE(AddBattleCamDist);

/// @evtapi
/// @param frozen
API_CALLABLE(FreezeBattleCam);

/// @evtapi
/// @param disable
API_CALLABLE(DisableBattleCamClampX);

/// @evtapi
/// @param x
/// @param y
/// @param z
API_CALLABLE(ForceBattleCamTarget);

/// @evtapi
/// @param param
/// @param value
API_CALLABLE(SetBattleCamParam);

/// @evtapi
/// @param preTargetMode
/// @param postTargetMode
/// @param done
API_CALLABLE(SetBattleCamTargetingModes);

/// @evtapi
/// @param presetIndex
API_CALLABLE(UseBattleCamPresetImmediately);

/// @evtapi
/// @param presetIndex
API_CALLABLE(UseBattleCamPresetWait);

/// @evtapi
/// @param actorID
/// @param partIndex
API_CALLABLE(BattleCamTargetActorPart);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
