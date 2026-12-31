#pragma once

#include "common.h"
#include "battle/battle.h"
#include "dx/config.h"
#include "dx/overlay.h"

#if DX_DEBUG_MENU

/// Change this when DebugSave changes, so that older saves are ignored.
#define DEBUG_SAVE_VERSION 0x44424701

#define DEBUG_MENU_MAX_DEPTH 6

/// Which menu is open.
typedef struct DebugMenuPlace {
    u32 titles[DEBUG_MENU_MAX_DEPTH - 1]; ///< Hashes of the submenu titles, outermost first
    s16 cursor;
    s8 depth;
    b8 isOpen;
} DebugMenuPlace;

typedef struct DebugCollisionOptions {
    b8 isShown;
    b8 cullBack;
    b8 showDisabled;
    b8 hideModels;
    b8 extrudeFaces;
    b8 highlightFloor;
    b8 highlightWall;
    s8 nearFadeDist;
} DebugCollisionOptions;

/// State of the debug menu that's kept when the game restarts. Aligned to fill whole flash pages.
typedef struct DebugSave {
    u32 version;
    DebugMenuPlace place;
    char battle[BATTLE_REF_MAX]; ///< The last battle started from the menu, or empty
    char stage[OVL_NAME_MAX];    ///< Its stage, or empty for the default
    b8 cheats[DEBUG_CHEAT_HIGH_JUMP + 1];
    DebugCollisionOptions collision;
} __attribute__((aligned(0x80))) DebugSave;

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Saved by fio_save_globals.
extern DebugSave gDebugSave;

/// Reads gDebugSave. Returns false, and clears it, if there isn't one from this version.
b32 fio_load_debug_save(void);

/// Restores the debug menu. Cheats and collision options are only kept when the game resumes from a quick save.
void dx_debug_load(void);

/// Saves the debug menu along with the save globals.
void dx_debug_save(void);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
