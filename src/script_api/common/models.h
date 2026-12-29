#ifndef _SCRIPT_API_COMMON_MODELS_H_
#define _SCRIPT_API_COMMON_MODELS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Offsets the model from its original position. Apply all [model
/// transforms](/papermario-dx/maps-and-stages/model-transforms/) for a frame before updating attached colliders with
/// [`UpdateColliderTransform`].
/// @evtapi
/// @param modelID
/// @param x
/// @param y
/// @param z
API_CALLABLE(TranslateModel);

/// Rotates the model by `angle` degrees around the axis vector (`x`, `y`, `z`).
/// @evtapi
/// @param modelID
/// @param angle
/// @param x
/// @param y
/// @param z
API_CALLABLE(RotateModel);

/// Scales each axis independently. A factor of `1` preserves the original size on that axis.
/// @evtapi
/// @param modelID
/// @param x
/// @param y
/// @param z
API_CALLABLE(ScaleModel);

/// Converts a `MODEL_` constant to an index in the list of loaded models.
/// @evtapi
/// @param modelID
/// @param outIndex
API_CALLABLE(GetModelIndex);

/// @evtapi
/// @param modelID
API_CALLABLE(InvalidateModelTransform);

/// Clones the given model.
/// @evtapi
/// @param modelID
/// @param newModelID
API_CALLABLE(CloneModel);

/// Returns the center of the given model.
/// @evtapi
/// @param modelID
/// @evtout LVar0 posX
/// @evtout LVar1 posY
/// @evtout LVar2 posZ
API_CALLABLE(GetModelCenter);

/// Assigns a [texture panner](/papermario-dx/maps-and-stages/texture-panning/) and enables scrolling. Models with the
/// same `panID` share offsets.
/// @evtapi
/// @param modelID
/// @param panID
API_CALLABLE(SetTexPanner);

/// @evtapi
/// @param modelID
/// @param bool
API_CALLABLE(SetCustomGfxEnabled);

/// Either parameter can be -1 for no change.
/// @evtapi
/// @param modelID
/// @param customGfxIndex
/// @param fogType
API_CALLABLE(SetModelCustomGfx);

/// Applies a tint mode to a list of models, a list of model groups, or the background.
/// `target`: see `ApplyTintTarget`.
/// @evtapi
/// @param target
/// @param modelIDList
/// @param tintType
API_CALLABLE(SetModelTintMode);

/// Sets the parameters for the specified environment tint mode.
/// @evtapi
/// @param tintType
/// @param arg0
/// @param arg1
/// @param arg2
/// @param arg3
/// @param arg4
/// @param arg5
/// @param arg6
/// @param arg7
/// @param arg8
API_CALLABLE(SetModelTintParams);

/// @evtapi
/// @param modelID
/// @param variation
API_CALLABLE(SetModelTexVariant);

/// Enables or disables texture panning on the given model.
/// @evtapi
/// @param modelID
/// @param bool
API_CALLABLE(EnableTexPanning);

/// Shows or hides a [model](/papermario-dx/maps-and-stages/models/) without changing collision. Use [`EnableGroup`] for
/// a group.
/// @evtapi
/// @param modelID
/// @param bool
API_CALLABLE(EnableModel);

/// Enables or disables the given group. `mode` can be 0 (disabled), 1 (enabled),
/// 2 (all others disabled), or 3 (all others enabled).
/// @evtapi
/// @param modelID
/// @param mode
API_CALLABLE(SetGroupVisibility);

/// Sets the U and V offsets for all models assigned to `panID` with [`SetTexPanner`]. Use tile `0` for the main
/// texture or `1` for the auxiliary texture.
/// @evtapi
/// @param panID
/// @param tile
/// @param offsetU
/// @param offsetV
API_CALLABLE(SetTexPanOffset);

/// @evtapi
/// @param index
/// @param preDisplayList
/// @param postDisplayList
API_CALLABLE(SetCustomGfx);

/// @evtapi
/// @param index
/// @param preFunc
/// @param postFunc
API_CALLABLE(SetCustomGfxBuilders);

/// Sets flags for models. `bool` is 1 to set or 0 to clear.
/// @evtapi
/// @param modelID
/// @param flagbits
/// @param bool
API_CALLABLE(SetModelFlags);

/// Sets up a [model group](/papermario-dx/maps-and-stages/model-transforms/#model-groups) for [`TranslateGroup`],
/// [`RotateGroup`], and [`ScaleGroup`]. Call once during setup.
/// @evtapi
/// @param modelID
API_CALLABLE(MakeTransformGroup);

/// @evtapi
/// @param modelID
/// @param bool
API_CALLABLE(SetTransformGroupEnabled);

/// Translates the given group's position.
/// @evtapi
/// @param modelID
/// @param x
/// @param y
/// @param z
API_CALLABLE(TranslateGroup);

/// Rotates the group by `angle` degrees around the axis vector (`x`, `y`, `z`).
/// @evtapi
/// @param modelID
/// @param angle
/// @param x
/// @param y
/// @param z
API_CALLABLE(RotateGroup);

/// Applies the same scale factors as [`ScaleModel`] to a group.
/// @evtapi
/// @param modelID
/// @param x
/// @param y
/// @param z
API_CALLABLE(ScaleGroup);

/// @evtapi
/// @param modelID
/// @param outGroupID
API_CALLABLE(GetTransformGroup);

/// Enables or disables the given group.
/// @evtapi
/// @param modelID
/// @param bool
API_CALLABLE(EnableGroup);

/// @evtapi
/// @param copyIndex
/// @param modelID
/// @param bool
API_CALLABLE(MakeLocalVertexCopy);

/// @evtapi
/// @param modelID
/// @param renderMode
API_CALLABLE(SetRenderMode);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
