#ifndef _SCRIPT_API_COMMON_CAMERA_H_
#define _SCRIPT_API_COMMON_CAMERA_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Enables or disables a [camera zone](/papermario-dx/world/camera/#camera-zones).
/// @evtapi
/// @param zoneID
/// @param bool
API_CALLABLE(SetZoneEnabled);

/// @evtapi
/// @param camID
/// @param enabled
API_CALLABLE(SetCamEnabled);

/// @evtapi
/// @param camID
/// @param enabled
API_CALLABLE(SetCamNoDraw);

/// @evtapi
/// @param camID
/// @param type
/// @param vfov
/// @param nearClip
/// @param farClip
API_CALLABLE(SetCamPerspective);

/// @evtapi
/// @param camID
/// @param mode
API_CALLABLE(SetCamUpdateMode);

/// @evtapi
/// @param camID
/// @param outPitch
/// @param outYaw
/// @param outDist
/// @param outOffsetY
API_CALLABLE(GrabCamera);

/// @evtapi
/// @param camID
/// @param outDist
API_CALLABLE(GetInterpCamDist);

/// @evtapi
/// @param camID
/// @param outOffsetY
API_CALLABLE(GetInterpCamOffsetY);

/// @evtapi
/// @param camID
/// @param dist
API_CALLABLE(SetInterpCamDist);

/// @evtapi
/// @param camID
/// @param offsetY
API_CALLABLE(SetInterpCamOffsetY);

/// @evtapi
/// @param camID
/// @param pitch
/// @param yaw
/// @param dist
/// @param offsetY
API_CALLABLE(SetInterpCamParams);

/// @evtapi
/// @param camID
/// @param skipRecalc
/// @param dist
/// @param fovScale
/// @param pitch
API_CALLABLE(SetNoInterpCamParams);

/// @evtapi
/// @param camID
/// @param startX
/// @param startY
/// @param width
/// @param height
API_CALLABLE(SetCamViewport);

/// @evtapi
/// @param camID
/// @param R
/// @param G
/// @param B
API_CALLABLE(SetCamBGColor);

/// @evtapi
/// @param camID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetCamLookTarget);

/// @evtapi
/// @param camID
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(SetCamTarget);

/// @evtapi
/// @param camID
/// @param useTarget
/// @param posX
/// @param posY
/// @param posZ
/// @param time
API_CALLABLE(InterpCamTargetPos);

/// @evtapi
/// @param camID
/// @param mode
/// @param duration
/// @param magnitude
API_CALLABLE(ShakeCam);

/// @evtapi
/// @param camID
/// @param enabled
API_CALLABLE(SetCamLeadPlayer);

/// @evtapi
API_CALLABLE(EnableCameraFollowPlayerY);

/// @evtapi
API_CALLABLE(DisableCameraFollowPlayerY);

/// @evtapi
API_CALLABLE(EnableCameraLeadingPlayer);

/// @evtapi
API_CALLABLE(DisableCameraLeadingPlayer);

/// @evtapi
/// @param camID
/// @param scale
API_CALLABLE(SetCamLeadScale);

/// @evtapi
/// @param camID
/// @param easingPhase
/// @param targetType
API_CALLABLE(PanToTarget);

/// @evtapi
/// @param camID
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(UseSettingsFrom);

/// @evtapi
/// @param camID
/// @param CamSettings
API_CALLABLE(LoadSettings);

/// @evtapi
/// @param camID
/// @param controlType
/// @param bool
API_CALLABLE(SetCamType);

/// @evtapi
/// @param camID
/// @param boomPitch
/// @param viewPitch
API_CALLABLE(SetCamPitch);

/// @evtapi
/// @param camID
/// @param boomLength
API_CALLABLE(SetCamDistance);

/// Sets point A of the camera's override settings. What the point does depends on the camera's type: see
/// [`CameraControlType`].
/// @evtapi
/// @param camID
/// @param x
/// @param z
API_CALLABLE(SetCamPosA);

/// Sets point B of the camera's override settings. What the point does depends on the camera's type: see
/// [`CameraControlType`].
/// @evtapi
/// @param camID
/// @param x
/// @param z
API_CALLABLE(SetCamPosB);

/// Sets point C of the camera's override settings, which only [`CAM_CONTROL_CONSTRAIN_TO_LINE`] and
/// [`CAM_CONTROL_LOOK_AT_POINT_CONSTRAIN_TO_LINE`] use.
///
/// With [`CAM_CONTROL_FIXED_POS_AND_ORIENTATION`], this sets the Y positions of points A and B instead: pass A's as
/// `x` and B's as `z`. The camera targets B, and ignores A's Y position.
/// @evtapi
/// @param camID
/// @param x
/// @param z
API_CALLABLE(SetCamPosC);

/// @evtapi
/// @param camID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPanTarget);

/// @evtapi
/// @param camID
/// @param speed
API_CALLABLE(SetCamSpeed);

/// @evtapi
/// @param camID
/// @param outType
/// @param outBool
API_CALLABLE(GetCamType);

/// @evtapi
/// @param camID
/// @param outBoomPitch
/// @param outViewPitch
API_CALLABLE(GetCamPitch);

/// @evtapi
/// @param camID
/// @param outBoomLength
API_CALLABLE(GetCamDistance);

/// @evtapi
/// @param camID
/// @param outX
/// @param outZ
API_CALLABLE(GetCamPosA);

/// @evtapi
/// @param camID
/// @param outX
/// @param outZ
API_CALLABLE(GetCamPosB);

/// Gets point C of the camera's override settings.
///
/// With [`CAM_CONTROL_FIXED_POS_AND_ORIENTATION`], this gets the Y positions of points A and B instead: A's as `outX`
/// and B's as `outZ`.
/// @evtapi
/// @param camID
/// @param outX
/// @param outZ
API_CALLABLE(GetCamPosC);

/// @evtapi
/// @param camID
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetCamPosition);

/// Waits at least one frame for the pan to reach `endInterpValue`. Pass `1.0` to wait for the entire pan.
/// @evtapi
/// @param camID
/// @param endInterpValue
API_CALLABLE(WaitForCam);

/// @evtapi
/// @param camID
/// @param moveSpeed
/// @param x
/// @param y
/// @param z
/// @param boomLength
/// @param boomPitch
/// @param viewPitch
API_CALLABLE(SetCamProperties);

/// @evtapi
/// @param camID
/// @param moveSpeed
/// @param offsetX
/// @param boomLength
/// @param boomPitch
/// @param viewPitch
API_CALLABLE(AdjustCam);

/// Applies a [Camera Target](/papermario-dx/world/camera/#using-a-camera-target). With **Generate pan motion**
/// enabled, waits for the camera to arrive. Otherwise, use [`PanToTarget`] to start the pan.
/// @evtapi
/// @param camID
/// @param marker
API_CALLABLE(UseCamTarget);

/// Returns control to the camera zones at the specified pan speed.
/// @evtapi
/// @param camID
/// @param moveSpeed
API_CALLABLE(ResetCam);

/// @evtapi
/// @evtout LVar0 x
/// @evtout LVar1 y
/// @evtout LVar2 z
API_CALLABLE(GetCamLookAtObjVector);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
