#ifndef _SCRIPT_API_COMMON_ENTITIES_H_
#define _SCRIPT_API_COMMON_ENTITIES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Creates an entity.
///
/// Takes a variable number of arguments depending on the entity blueprint.
/// @evtapi
/// @param blueprint
/// @param x
/// @param y
/// @param z
/// @param flags
/// @param ...
/// @param MAKE_ENTITY_END
/// @evtout LVar0 entityID
API_CALLABLE(MakeEntity);

/// Creates an [entity](/papermario-dx/world/entities/) or item with the settings from an Entity marker.
/// @evtapi
/// @param marker
/// @evtout LVar0 entityID, or the item entity's index
API_CALLABLE(MakeMarkerEntity);

/// @evtapi
/// @param cullMode
API_CALLABLE(SetEntityCullMode);

/// @evtapi
/// @param bool
API_CALLABLE(UseDynamicShadow);

/// @evtapi
/// @param Script
API_CALLABLE(AssignScript);

/// @evtapi
/// @param flagVar
API_CALLABLE(AssignSwitchFlag);

/// @evtapi
/// @param flagVar
API_CALLABLE(AssignBlockFlag);

/// @evtapi
/// @param flagVar
API_CALLABLE(AssignChestFlag);

/// @evtapi
/// @param flagVar
API_CALLABLE(AssignPanelFlag);

/// @evtapi
/// @param flagVar
API_CALLABLE(AssignCrateFlag);

/// @evtapi
/// @param entityID
/// @param x
/// @param y
/// @param z
API_CALLABLE(GetEntityPosition);

/// @evtapi
/// @param entityID
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetEntityPosition);

/// Sets ENTITY_FLAG_USED for a given entity. Use this to open padlocks and remotely
/// trigger item blocks.
/// @evtapi
/// @param entityID
API_CALLABLE(SetEntityUsed);

/// Removes a trigger previously bound with [`BindTrigger`].
/// @evtapi
/// @param triggerPtr
API_CALLABLE(DeleteTrigger);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
