#ifndef _SCRIPT_API_COMMON_COLLIDERS_H_
#define _SCRIPT_API_COMMON_COLLIDERS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Changes the collider and its descendants. The [`ColliderFlagsModifyMode`] selects which flags to change.
/// [`MODIFY_COLLIDER_FLAGS_SET_SURFACE`] replaces only the low byte with a [`SurfaceType`].
/// @evtapi
/// @param mode
/// @param colliderID
/// @param flags
API_CALLABLE(ModifyColliderFlags);

/// @evtapi
/// @param LavaResetList
API_CALLABLE(ResetFromLava);

/// Returns the center of the given collider.
/// @evtapi
/// @param colliderID
/// @evtout LVar0 posX
/// @evtout LVar1 posY
/// @evtout LVar2 posZ
API_CALLABLE(GetColliderCenter);

/// Attaches a [collider](/papermario-dx/maps-and-stages/colliders/) to a model and applies the initial transform. Use
/// [`UpdateColliderTransform`] after subsequent changes.
/// @evtapi
/// @param colliderID
/// @param modelID
API_CALLABLE(ParentColliderToModel);

/// Applies the transform of the model assigned by [`ParentColliderToModel`]. Call after the last transform of each
/// frame that moves the model.
/// @evtapi
/// @param colliderID
API_CALLABLE(UpdateColliderTransform);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
