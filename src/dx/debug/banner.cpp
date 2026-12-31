#include "common.h"
#if DX_DEBUG_MENU
#include "battle/battle.h"
#include "dx/debug/menu.hpp"
#include "dx/debug/text.hpp"
#include "dx/overlay.h"

#include <string.h>

constexpr s32 BANNER_Y = 222;
constexpr s32 STORY_Y = 3;

static char MapName[16];
static s32 MapEntry;
static char StageName[OVL_NAME_MAX];
static char BattleName[BATTLE_REF_MAX];

void dx_debug_set_map_info(const char* mapName, s32 entryID) {
    strcpy(MapName, mapName);
    MapEntry = entryID;
}

void dx_debug_set_battle_info(const char* battle, const char* stageName) {
    strncpy(StageName, stageName, sizeof(StageName) - 1);
    StageName[sizeof(StageName) - 1] = '\0';
    s32 len = strlen(StageName);
    if (len > 6 && strcmp(StageName + len - 6, "_shape") == 0) {
        // trim "_shape" from name
        StageName[len - 6] = '\0';
    }
    strncpy(BattleName, battle, sizeof(BattleName) - 1);
    BattleName[sizeof(BattleName) - 1] = '\0';
}

static void draw_world_banner() {
    s32 posStyle = dx_debug_is_cheat_enabled(DEBUG_CHEAT_SPEED_MODE) ? DRAW_MSG_STYLE_RAINBOW : 0;

    DebugText::format("Pos:").draw(20, BANNER_Y);
    DebugText::format("%5ld", round(gPlayerStatus.pos.x)).draw(48, BANNER_Y, MSG_PAL_WHITE, posStyle);
    DebugText::format("%5ld", round(gPlayerStatus.pos.y)).draw(80, BANNER_Y, MSG_PAL_WHITE, posStyle);
    DebugText::format("%5ld", round(gPlayerStatus.pos.z)).draw(112, BANNER_Y, MSG_PAL_WHITE, posStyle);
    if (dx_debug_is_cheat_enabled(DEBUG_CHEAT_GOD_MODE)) {
        DebugText::format("(GOD MODE)").draw(151, BANNER_Y, MSG_PAL_YELLOW);
    }
    DebugText::format("Map: %7s (%lX)", MapName, MapEntry).draw(220, BANNER_Y);

    DebugText::format("Story:").draw(20, STORY_Y);
    DebugText::format("%s", story_progress_name(evt_get_variable(nullptr, GB_StoryProgress))).draw(60, STORY_Y);
}

static void draw_battle_banner() {
    DebugText stage = DebugText::format("%.15s", StageName);
    s32 right = SCREEN_XMAX - stage.width();
    const char* separator = strchr(BattleName, ':');

    stage.draw(right, BANNER_Y);
    if (dx_debug_is_cheat_enabled(DEBUG_CHEAT_GOD_MODE)) {
        DebugText godMode = DebugText::format("(GOD MODE)");
        right -= godMode.width() + 8;
        godMode.draw(right, BANNER_Y, MSG_PAL_YELLOW);
    }

    DebugText battle = separator == nullptr
        ? DebugText::format("%s", BattleName)
        : DebugText::format("%.*s : %s", (int) (separator - BattleName), BattleName, separator + 1);
    battle.fit(right - SCREEN_XMIN - 8).draw(SCREEN_XMIN, BANNER_Y);
}

void draw_banner() {
    if (gGameStatus.context == CONTEXT_WORLD) {
        draw_world_banner();
    } else if (gGameStatus.context == CONTEXT_BATTLE) {
        draw_battle_banner();
    }
}

#endif
