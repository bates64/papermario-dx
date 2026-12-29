#ifndef _SCRIPT_API_COMMON_PLAYER_H_
#define _SCRIPT_API_COMMON_PLAYER_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Hides the player's shadow if `hide` is `true`, shows it if `false`.
/// @evtapi
/// @param hide
/// See [`disable_player_shadow`], [`enable_player_shadow`].
API_CALLABLE(HidePlayerShadow);

/// Disables player physics if `disable` is `true`, enables it if `false`.
/// @evtapi
/// @param disable
/// See [`disable_player_static_collisions`], [`enable_player_static_collisions`].
API_CALLABLE(DisablePlayerPhysics);

/// Suspends [player and partner controls](/papermario-dx/engine-systems/input/#disabling-player-control) and the
/// status menu. Each call with `true` needs a matching call with `false`.
/// @evtapi
/// @param disable
API_CALLABLE(DisablePlayerInput);

/// Sets the player position. A `y` of `-1000` is used for hiding the player.
/// @evtapi
/// @param x
/// @param y
/// @param z
/// See [`GetPlayerPos`].
API_CALLABLE(SetPlayerPos);

/// Overrides the player collision size.
/// @evtapi
/// @param height
/// @param diameter
API_CALLABLE(SetPlayerCollisionSize);

/// Sets the move speed of the player for subsequent [`PlayerMoveTo`] calls.
/// @evtapi
/// @param speed
/// See [`SetNpcSpeed`].
API_CALLABLE(SetPlayerSpeed);

/// @evtapi
/// @param jumpScale
API_CALLABLE(SetPlayerJumpscale);

/// @evtapi
/// @param playerAnim
API_CALLABLE(SetPlayerAnimation);

/// @evtapi
/// @param actionState
API_CALLABLE(SetPlayerActionState);

/// @evtapi
/// @param animationSpeed
API_CALLABLE(SetPlayerAnimationSpeed);

/// @evtapi
/// @param goalX
/// @param goalZ
/// @param time
API_CALLABLE(PlayerMoveTo);

/// @evtapi
/// @param targetX
/// @param targetZ
/// @param speed
API_CALLABLE(func_802D1270);

/// @evtapi
/// @param targetX
/// @param targetZ
/// @param duration
API_CALLABLE(func_802D1380);

/// @evtapi
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param arcHeight
API_CALLABLE(PlayerJump);

/// @evtapi
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param arcHeight
API_CALLABLE(PlayerJump1);

/// @evtapi
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param arcHeight
API_CALLABLE(PlayerJump2);

/// @evtapi
/// @param targetAngle
/// @param time
API_CALLABLE(InterpPlayerYaw);

/// @evtapi
/// @param facingTarget
/// @param targets
/// @param fixed
API_CALLABLE(PlayerFaceNpc);

/// @evtapi
/// @param outYaw
API_CALLABLE(GetPlayerTargetYaw);

/// @evtapi
/// @param bits
/// @param mode
API_CALLABLE(SetPlayerFlagBits);

/// @evtapi
/// @param outActionState
API_CALLABLE(GetPlayerActionState);

/// @evtapi
/// @param outDisguise
API_CALLABLE(GetPeachDisguise);

/// @evtapi
/// @param disguise
API_CALLABLE(SetAvailableDisguise);

/// Prevents Peach's next Sneaky Parasol disguise attempt from succeeding.
/// @evtapi
API_CALLABLE(PreventNextPeachDisguise);

/// @evtapi
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPlayerPos);

/// @evtapi
/// @param outAnimation
API_CALLABLE(GetPlayerAnimation);

/// @evtapi
API_CALLABLE(FullyRestoreHPandFP);

/// @evtapi
API_CALLABLE(FullyRestoreSP);

/// @evtapi
/// @param moveDist
/// @param time
/// @evtout LVar1 goalPosX
/// @evtout LVar2 goalPosY
/// @evtout LVar3 goalPosZ
/// @evtout LVar5 offsetStep
API_CALLABLE(UseEntryHeading);

/// @evtapi
API_CALLABLE(RestorePlayerCameraFollow);

/// @evtapi
/// @param moveDist
/// @param entryID
/// @evtout LVar1 goalPosX
/// @evtout LVar2 goalPosY
/// @evtout LVar3 goalPosZ
API_CALLABLE(UseExitHeading);

/// Block the script until the player is touching a floor in a controllable action state
/// (idle, walk, spin, etc)
/// @evtapi
API_CALLABLE(AwaitPlayerTouchingFloor);

/// Block the script until the player is touching a floor regardless of action state
/// @evtapi
API_CALLABLE(AwaitAnyPlayerFloorTouch);

/// @evtapi
/// @param outResult
API_CALLABLE(IsPlayerOnValidFloor);

/// @evtapi
/// @param outResult
API_CALLABLE(GetPlayerFloorCollider);

/// @evtapi
API_CALLABLE(WaitForPlayerMoveToComplete);

/// @evtapi
API_CALLABLE(WaitForPlayerInputEnabled);

/// @evtapi
/// @param animPart
/// @param imgfxType
/// @param ...
API_CALLABLE(UpdatePlayerImgFX);

/// @evtapi
/// @param flags
API_CALLABLE(SetPlayerImgFXFlags);

/// @evtapi
/// @param targetX
/// @param targetZ
/// @param duration
API_CALLABLE(FacePlayerTowardPoint);

/// @evtapi
/// @param disabled
API_CALLABLE(DisablePulseStone);

/// Enables and disables the 8-bit Mario easter egg.
///
/// @evtapi
/// @param disable
///
/// Whilst active, the player uses a retro sprite, and the following actions are disabled:
/// - Spin dash
/// - Hammer
/// - Spin jump and tornado jump
/// - Menus
/// - Partner usage and partner switching
///
/// See [`PA_FLAG_8BIT_MARIO`].
API_CALLABLE(Disable8bitMario);

/// @evtapi
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetPlayerPushVelocity);

/// @evtapi
/// @param X
/// @param Z
/// @param radius
API_CALLABLE(AwaitPlayerApproach);

/// @evtapi
/// @param X
/// @param Z
/// @param radius
/// @param outIsWithin
API_CALLABLE(IsPlayerWithin);

/// @evtapi
/// @param X
/// @param Z
/// @param radius
API_CALLABLE(AwaitPlayerLeave);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
