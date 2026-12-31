#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/menu.hpp"
#include "dx/debug/ui.hpp"
#include "game_modes.h"
#include "map.h"

#include <span>
#include <string.h>

struct DebugMap {
    const char* id;
    const char* name;
    std::span<const char* const> entries;
};

struct DebugArea {
    const char* id;
    const char* name;
    std::span<const DebugMap> maps;
};

// In the same order as gAreas.
#include "dx/debug/maps.inc.c"

const char* area_name(const char* id) {
    for (const DebugArea& area : DEBUG_AREAS) {
        s32 length = strlen(area.id);
        bool isLetterNext = id[length] >= 'a' && id[length] <= 'z';
        if (strncmp(id, area.id, length) == 0 && !isLetterNext) {
            return area.name;
        }
    }
    return "";
}

static void warp(s32 areaID, s32 mapID, s32 entryID) {
    force_end_battle();
    gGameStatus.areaID = areaID;
    gGameStatus.mapID = mapID;
    gGameStatus.entryID = entryID;
    set_map_transition_effect(TRANSITION_STANDARD);
    set_game_mode(GAME_MODE_CHANGE_MAP);
    play_ambient_sounds(AMBIENT_SILENT_LAVA, 1);
}

static bool is_current_map(s32 areaID, s32 mapID) {
    return areaID == gGameStatus.areaID && mapID == gGameStatus.mapID;
}

static void map_menu(Ui& ui, s32 areaID, s32 mapID) {
    const DebugMap& map = DEBUG_AREAS[areaID].maps[mapID];

    auto menu = ui.menu_with_id(map.id, map.name);
    if (!menu) {
        return;
    }
    for (s32 entryID = 0; entryID < (s32) map.entries.size(); entryID++) {
        if (ui.button("%s", map.entries[entryID])) {
            warp(areaID, mapID, entryID);
            ui.hide();
        }
        if (is_current_map(areaID, mapID) && entryID == gGameStatus.entryID) {
            ui.set_default_focus();
        }
    }
}

static void area_menu(Ui& ui, s32 areaID) {
    const DebugArea& area = DEBUG_AREAS[areaID];

    auto menu = ui.menu_with_id(area.id, area.name);
    if (!menu) {
        return;
    }
    for (s32 mapID = 0; mapID < (s32) area.maps.size(); mapID++) {
        map_menu(ui, areaID, mapID);
        if (is_current_map(areaID, mapID)) {
            ui.set_default_focus();
        }
    }
}

void map_select_menu(Ui& ui) {
    auto menu = ui.menu("Map Select");
    if (!menu) {
        return;
    }
    if (ui.button("Reload Map")) {
        warp(gGameStatus.areaID, gGameStatus.mapID, gGameStatus.entryID);
        ui.hide();
    }
    ui.separator();
    for (s32 areaID = 0; areaID < ARRAY_COUNT(DEBUG_AREAS); areaID++) {
        area_menu(ui, areaID);
        if (areaID == gGameStatus.areaID) {
            ui.set_default_focus();
        }
    }
}

#endif
