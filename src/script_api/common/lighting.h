#ifndef _SCRIPT_API_COMMON_LIGHTING_H_
#define _SCRIPT_API_COMMON_LIGHTING_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Applies a [sprite shading profile](/papermario-dx/maps-and-stages/lighting/). Pass `MAP_SPRITE_SHADING` for the
/// stage profile or `nullptr` to turn shading off. Maps apply their profile on load.
/// @evtapi
/// @param shading
API_CALLABLE(SetSpriteShading);

/// @evtapi
/// @param enable
API_CALLABLE(EnableSpriteShading);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
