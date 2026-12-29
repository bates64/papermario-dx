#ifndef _SCRIPT_API_COMMON_VIRTUAL_ENTITIES_H_
#define _SCRIPT_API_COMMON_VIRTUAL_ENTITIES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
API_CALLABLE(InitVirtualEntityList);

/// @evtapi
/// @param index
/// @param EntityModelScript
API_CALLABLE(CreateVirtualEntityAt);

/// @evtapi
/// @param outIndex
/// @param EntityModelScript
API_CALLABLE(CreateVirtualEntity);

/// @evtapi
/// @param outIndex
/// @param EntityModelScript
API_CALLABLE(CreateVirtualEntity_ALT);

/// @evtapi
/// @param index
API_CALLABLE(DeleteVirtualEntity);

/// @evtapi
/// @param index
/// @param EntityModelScript
API_CALLABLE(SetVirtualEntityRenderCommands);

/// @evtapi
/// @param index
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(SetVirtualEntityPosition);

/// @evtapi
/// @param index
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetVirtualEntityPosition);

/// @evtapi
/// @param index
/// @param rotX
/// @param rotY
/// @param rotZ
API_CALLABLE(SetVirtualEntityRotation);

/// @evtapi
/// @param index
/// @param sx
/// @param sy
/// @param sz
API_CALLABLE(SetVirtualEntityScale);

/// @evtapi
/// @param index
/// @param speed
API_CALLABLE(SetVirtualEntityMoveSpeed);

/// @evtapi
/// @param index
/// @param gravity
API_CALLABLE(SetVirtualEntityJumpGravity);

/// @evtapi
/// @param index
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param time
API_CALLABLE(VirtualEntityMoveTo);

/// @evtapi
/// @param index
/// @param goalX
/// @param goalY
/// @param goalZ
/// @param time
API_CALLABLE(VirtualEntityJumpTo);

/// @evtapi
/// @param index
API_CALLABLE(VirtualEntityLandJump);

/// @evtapi
/// @param index
/// @param bits
API_CALLABLE(SetVirtualEntityFlags);

/// @evtapi
/// @param index
/// @param bits
/// @param mode
API_CALLABLE(SetVirtualEntityFlagBits);

/// @evtapi
/// @param index
/// @param mode
API_CALLABLE(SetVirtualEntityRenderMode);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
