#include "common.h"
#if DX_DEBUG_MENU
#include "battle/action_cmd.h"
#include "battle/battle.h"
#include "battle/menu.h"
#include "battle/partner.h"
#include "battle/script_module.h"
#include "dx/boot.h"
#include "dx/debug/menu.hpp"
#include "dx/debug/save.h"
#include "dx/debug/ui.hpp"
#include "dx/overlay.h"
#include "nu/nusys.h"

#include <algorithm>
#include <span>
#include <string.h>

constexpr s32 MAX_LINES = 6;
constexpr s32 LINE_LENGTH = 64;
constexpr s32 MAX_BATTLES = 256;

// Copies of what the menus show, so that the area doesn't stay loaded.
static struct {
    char name[OVL_NAME_MAX];
    s32 battleCount;
    u16 battleNames[MAX_BATTLES];
    char text[0x1000];
} Area;
static s32 AreaIndex = -1;

static struct {
    s32 lineCount;
    char stage[OVL_NAME_MAX];
    char lines[MAX_LINES][LINE_LENGTH];
} Preview;
static s32 PreviewArea = -1;
static s32 PreviewBattle;

static constexpr auto& LastBattle = gDebugSave.battle;
static constexpr auto& LastStage = gDebugSave.stage;

static bool DiscardFrame;

b32 dx_debug_consume_discard_frame(void) {
    b32 discard = DiscardFrame;
    DiscardFrame = false;
    return discard;
}

void force_end_battle() {
    if (gGameStatus.context != CONTEXT_BATTLE) {
        return;
    }

    // Debug actions run while drawing UI. Finish older graphics tasks and
    // discard this frame's unsubmitted display list before freeing its data.
    nuGfxTaskAllEndWait();
    DiscardFrame = true;
    kill_all_scripts();
    for (s32 i = 0; i < ARRAY_COUNT(gBattleStatus.enemyActors); i++) {
        btl_delete_actor(gBattleStatus.enemyActors[i]);
        ASSERT(gBattleStatus.enemyActors[i] == nullptr);
    }
    btl_delete_actor(gBattleStatus.partnerActor);
    ASSERT(gBattleStatus.partnerActor == nullptr);
    if (gBattleStatus.playerActor != nullptr) {
        btl_delete_player_actor(gBattleStatus.playerActor);
        gBattleStatus.playerActor = nullptr;
    }
    remove_all_effects();
    set_windows_visible(0);
    unload_action_command();
    unload_battle_script();
    unload_battle_partner();
    unload_battle_menu();
    btl_set_state(BATTLE_STATE_NONE);
    gLastDrawBattleState = gBattleState;

    state_init_end_battle();
    for (s32 i = 0; i < 8; i++) {
        state_step_end_battle();
    }
}

void dx_debug_begin_battle_with_ref(const char* battle, const char* stage) {
    char areaName[BATTLE_KEY_MAX];
    b32 restarting = gGameStatus.context == CONTEXT_BATTLE;

    ASSERT(split_battle_ref(battle, areaName) != nullptr);
    // The inputs can belong to the battle being torn down below.
    memmove(LastBattle, battle, strlen(battle) + 1);
    if (stage != nullptr) {
        ASSERT(strlen(stage) < sizeof(LastStage));
        memmove(LastStage, stage, strlen(stage) + 1);
    } else {
        LastStage[0] = '\0';
    }
    dx_debug_save();
    force_end_battle();
    dx_begin_battle(LastBattle, LastStage[0] == '\0' ? nullptr : LastStage, restarting);
}

static void copy_actor_name(char (&dest)[LINE_LENGTH], const char* ref) {
    char overlayName[ACTOR_KEY_MAX];

    if (ref == nullptr) {
        strcpy(dest, "(anonymous)");
        return;
    }
    const char* variant = split_actor_ref(ref, overlayName);
    ASSERT_MSG(variant != nullptr, "Invalid actor reference '%.127s'", ref);
    sprintf(dest, "%.63s", variant[0] != '\0' ? variant : overlayName);
}

class LoadedArea {
public:
    explicit LoadedArea(const char* name)
        : overlay(ovl_load(name, OVL_BATTLE_AREA)) {
        area = (const BattleArea*) ovl_import(overlay, BATTLE_AREA_EXPORT_NAME);
    }
    LoadedArea(const LoadedArea&) = delete;
    LoadedArea& operator=(const LoadedArea&) = delete;
    ~LoadedArea() {
        // The current battle still needs its area.
        if (area == nullptr || area != get_loaded_battle_area()) {
            ovl_unload(overlay);
        }
    }

    std::span<const Battle> battles() const {
        return area == nullptr ? std::span<const Battle>() : std::span(*area->battles, area->battleCount);
    }

private:
    Overlay* overlay;
    const BattleArea* area;
};

static void load_area(s32 areaIndex) {
    u32 textSize = 0;

    if (AreaIndex == areaIndex) {
        return;
    }
    AreaIndex = areaIndex;
    Area.battleCount = 0;
    ovl_get_name(OVL_BATTLE_AREA, areaIndex, Area.name);

    LoadedArea area(Area.name);
    for (const Battle& battle : area.battles()) {
        u32 size = strlen(battle.name) + 1;

        ASSERT(Area.battleCount < MAX_BATTLES);
        ASSERT(textSize + size <= sizeof(Area.text));
        memcpy(&Area.text[textSize], battle.name, size);
        Area.battleNames[Area.battleCount++] = textSize;
        textSize += size;
    }
}

static void load_preview(s32 battleIndex) {
    PreviewArea = AreaIndex;
    PreviewBattle = battleIndex;

    LoadedArea area(Area.name);
    const Battle& battle = area.battles()[battleIndex];
    s32 actorCount = battle.formationSize;

    sprintf(Preview.stage, "%.63s", battle.stage);
    Preview.lineCount = MIN(actorCount, MAX_LINES);
    for (s32 i = 0; i < Preview.lineCount; i++) {
        copy_actor_name(Preview.lines[i], (*battle.formation)[i].overlay);
    }
    if (actorCount > MAX_LINES) {
        sprintf(Preview.lines[MAX_LINES - 1], "... and %ld more", actorCount - (MAX_LINES - 1));
    }
}

/// `chosen` is empty for the battle's default stage.
static void stage_menu(Ui& ui, char (&chosen)[OVL_NAME_MAX]) {
    auto menu = ui.menu("Stage: %s", chosen[0] == '\0' ? Preview.stage : chosen);
    if (!menu) {
        return;
    }
    if (ui.button("Default (%s)", Preview.stage)) {
        chosen[0] = '\0';
        ui.back();
    }
    for (s32 i = 0; i < ovl_get_count(OVL_STAGE); i++) {
        char name[OVL_NAME_MAX] = "";

        if (ui.is_next_drawn()) {
            ovl_get_name(OVL_STAGE, i, name);
        }
        if (ui.button("%s", name)) {
            strcpy(chosen, name);
            ui.back();
        }
    }
}

static void battle_menu(Ui& ui, s32 battleIndex) {
    static char stage[OVL_NAME_MAX];
    const char* name = &Area.text[Area.battleNames[battleIndex]];

    auto menu = ui.menu("%s", name);
    if (!menu) {
        return;
    }
    if (PreviewArea != AreaIndex || PreviewBattle != battleIndex) {
        load_preview(battleIndex);
        stage[0] = '\0';
    }
    if (ui.button("Start Battle")) {
        char ref[BATTLE_REF_MAX];

        sprintf(ref, "%s:%s", Area.name, name);
        ui.hide();
        dx_debug_begin_battle_with_ref(ref, stage[0] == '\0' ? nullptr : stage);
    }
    stage_menu(ui, stage);
    ui.separator();
    for (s32 i = 0; i < Preview.lineCount; i++) {
        ui.text("%s", Preview.lines[i]);
    }
}

static void battle_area_menu(Ui& ui, s32 areaIndex) {
    char name[OVL_NAME_MAX] = "";

    if (ui.is_next_drawn()) {
        ovl_get_name(OVL_BATTLE_AREA, areaIndex, name);
    }
    auto menu = ui.menu_with_id(name, area_name(name));
    if (!menu) {
        return;
    }
    load_area(areaIndex);
    for (s32 i = 0; i < Area.battleCount; i++) {
        battle_menu(ui, i);
    }
}

static bool overlay_exists(OverlayType type, const char* name) {
    char other[OVL_NAME_MAX];

    for (s32 i = 0; i < ovl_get_count(type); i++) {
        if (ovl_get_name(type, i, other) && strcmp(other, name) == 0) {
            return true;
        }
    }
    return false;
}

/// Whether the last battle can be repeated. It might be from before the mod was changed.
static bool last_battle_exists() {
    char areaName[BATTLE_KEY_MAX];

    if (LastBattle[0] == '\0') {
        return false;
    }
    const char* name = split_battle_ref(LastBattle, areaName);
    if (name == nullptr || !overlay_exists(OVL_BATTLE_AREA, areaName)
        || (LastStage[0] != '\0' && !overlay_exists(OVL_STAGE, LastStage)))
    {
        return false;
    }
    LoadedArea area(areaName);
    return std::ranges::any_of(area.battles(), [name](const Battle& battle) { return strcmp(battle.name, name) == 0; });
}

void battle_select_menu(Ui& ui) {
    static bool isOpen;
    static bool canRepeat;

    auto menu = ui.menu("Battle Select");
    if (!menu) {
        isOpen = false;
        return;
    }
    // Menus are remembered by position, so the list can't change while it's open.
    if (!isOpen) {
        isOpen = true;
        canRepeat = last_battle_exists();
    }
    if (canRepeat && ui.button("Repeat %s", LastBattle)) {
        ui.hide();
        dx_debug_begin_battle_with_ref(LastBattle, LastStage[0] == '\0' ? nullptr : LastStage);
    }
    ui.separator();
    for (s32 i = 0; i < ovl_get_count(OVL_BATTLE_AREA); i++) {
        battle_area_menu(ui, i);
    }
}

#endif
