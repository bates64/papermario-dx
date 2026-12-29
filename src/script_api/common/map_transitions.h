#ifndef _SCRIPT_API_COMMON_MAP_TRANSITIONS_H_
#define _SCRIPT_API_COMMON_MAP_TRANSITIONS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Moves the player to an [entry on another map](/papermario-dx/world/entries-and-exits/). Pass a destination
/// marker or the map name and entry ID as separate arguments.
/// @evtapi
/// @param entry
API_CALLABLE(GotoMap);

/// Makes the player go to an entry marker of another map, such as `$kmr_03.Front`, with a unique fadeout effect. Also
/// takes the map's name and the entry ID in place of the marker.
/// @evtapi
/// @param entry
/// @param transitionType
/// See [`ScreenTransition`].
API_CALLABLE(GotoMapSpecial);

/// @evtapi
/// @param areaID
/// @param mapID
/// @param entryID
API_CALLABLE(GotoMapByID);

/// Returns the entryID of the Entry that the player entered the map from.
/// @evtapi
/// @param outEntryID
API_CALLABLE(GetEntryID);

/// Returns the mapID of the map the player is currently on.
/// @evtapi
/// @param outMapID
API_CALLABLE(GetMapID);

/// Returns the way the player loaded into the map, commonly used to put the player in the correct position for save
/// blocks.
/// @evtapi
/// @param outLoadType
API_CALLABLE(GetLoadType);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
