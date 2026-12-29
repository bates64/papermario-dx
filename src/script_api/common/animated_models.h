#ifndef _SCRIPT_API_COMMON_ANIMATED_MODELS_H_
#define _SCRIPT_API_COMMON_ANIMATED_MODELS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
API_CALLABLE(InitAnimatedModels);

/// @evtapi
/// @param animModelIndex
/// @param AnimatedModelTree
API_CALLABLE(LoadAnimatedModel);

/// @evtapi
/// @param animModelIndex
/// @param AnimatedModelTree
API_CALLABLE(LoadAnimatedMesh);

/// @evtapi
/// @param animModelIndex
/// @param ModelAnimation
API_CALLABLE(PlayModelAnimation);

/// @evtapi
/// @param animModelIndex
/// @param ModelAnimation
/// @param startTime
API_CALLABLE(PlayModelAnimationStartingFrom);

/// @evtapi
/// @param animModelIndex
/// @param ModelAnimation
API_CALLABLE(ChangeModelAnimation);

/// @evtapi
/// @param animModelIndex
/// @param x
/// @param y
/// @param z
API_CALLABLE(SetAnimatedModelRootPosition);

/// @evtapi
/// @param animModelIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetAnimatedModelRootPosition);

/// @evtapi
/// @param animModelIndex
/// @param Dx
/// @param Dy
/// @param Dz
API_CALLABLE(AddAnimatedModelRootPosition);

/// @evtapi
/// @param animModelIndex
/// @param Rx
/// @param Ry
/// @param Rz
API_CALLABLE(SetAnimatedModelRootRotation);

/// @evtapi
/// @param animModelIndex
/// @param Sx
/// @param Sy
/// @param Sz
API_CALLABLE(SetAnimatedModelRootScale);

/// @evtapi
/// @param animModelIndex
/// @param renderMode
API_CALLABLE(SetAnimatedModelRenderMode);

/// @evtapi
/// @param animModelIndex
API_CALLABLE(DeleteAnimatedModel);

/// @evtapi
/// @param animModelIndex
/// @param bits
/// @param mode
API_CALLABLE(SetAnimatorFlags);

/// @evtapi
/// @param animatorIndex
/// @param nodeIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetAnimatedNodePosition);

/// @evtapi
/// @param animatorIndex
/// @param nodeIndex
/// @param outRotX
/// @param outRotY
/// @param outRotZ
API_CALLABLE(GetAnimatedNodeRotation);

/// @evtapi
/// @param animatorIndex
/// @param treeIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetAnimatedPositionByTreeIndex);

/// @evtapi
/// @param animatorIndex
/// @param treeIndex
/// @param outRotX
/// @param outRotY
/// @param outRotZ
API_CALLABLE(GetAnimatedRotationByTreeIndex);

/// @evtapi
/// @param animatorIndex
/// @param nodeID
/// @param bits
/// @param mode
API_CALLABLE(SetAnimatedNodeFlags);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
