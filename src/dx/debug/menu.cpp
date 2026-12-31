#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/menu.hpp"
#include "dx/boot.h"
#include "dx/debug/evt_test.h"
#include "dx/debug/save.h"
#include "dx/debug/ui.hpp"
#include "fio.h"
#include "game_modes.h"
#include "hud_element.h"

// Draws can be skipped for a few game steps, but some game modes never draw the menu,
// so the game gets its input back after this many steps without a menu update.
constexpr s32 INPUT_CAPTURE_TIMEOUT = 8;
constexpr s32 STICK_THRESHOLD = 36;

enum class Screen {
    NONE,
    MENU,
    EVT_DEBUGGER,
};

static constinit Ui DebugUi;
static Screen OpenScreen = Screen::NONE;
static bool IsAvailable;

// Includes BUTTON_STICK_ directions.
static u32 Buttons;
// Buttons the game doesn't see until they're released.
static u16 HiddenButtons;
static u8 StepsSinceUpdate;

static constexpr auto& Cheats = gDebugSave.cheats;

static const struct {
    s32 value;
    const char* name;
} StoryProgressNames[] = {
#include "story_progress_names.h"
};

const char* story_progress_name(s32 value) {
    for (const auto& progress : StoryProgressNames) {
        if (progress.value == value) {
            return progress.name;
        }
    }
    return "???";
}

b32 dx_debug_is_cheat_enabled(DebugCheat cheat) {
    return Cheats[cheat];
}

void dx_debug_load(void) {
    bool isResuming = fio_load_debug_save() && gSaveGlobals.bootTo == BOOT_TO_RECORD;

    if (!isResuming) {
        bzero(gDebugSave.cheats, sizeof(gDebugSave.cheats));
        gDebugSave.collision = { .cullBack = true, .showDisabled = true, .nearFadeDist = 1 };
        gDebugSave.place.isOpen = false;
    }
    if (Cheats[DEBUG_CHEAT_SPEED_MODE]) {
        gGameStatus.debugEnemyContact = DEBUG_CONTACT_CANT_TOUCH;
    }
    DebugUi.restore(gDebugSave.place);
    if (gDebugSave.place.isOpen) {
        OpenScreen = Screen::MENU;
    }
}

void dx_debug_save(void) {
    gDebugSave.place = DebugUi.place();
    fio_save_globals();
}

static void full_restore() {
    gPlayerData.curHP = gPlayerData.curMaxHP;
    gPlayerData.curFP = gPlayerData.curMaxFP;
    gPlayerData.starPower = gPlayerData.maxStarPower * SP_PER_BAR;
    sfx_play_sound(SOUND_UNUSED_STAR_SPIRIT_APPEARS);
}

static void quick_save() {
    sfx_play_sound(SOUND_MENU_SHOW_CHOICE);
    dx_quick_save();
}

static void quick_load() {
    force_end_battle();
    fio_load_game(gGameStatus.saveSlot);
    set_map_transition_effect(TRANSITION_STANDARD);
    set_game_mode(GAME_MODE_ENTER_WORLD);
}

static void story_menu(Ui& ui) {
    auto menu = ui.menu("Set Story Byte");
    if (!menu) {
        return;
    }
    s32 current = evt_get_variable(nullptr, GB_StoryProgress);
    for (const auto& progress : StoryProgressNames) {
        if (ui.button("%s", progress.name)) {
            evt_set_variable(nullptr, GB_StoryProgress, progress.value);
            ui.back();
        }
        if (progress.value == current) {
            ui.set_default_focus();
        }
    }
}

static void partners_menu(Ui& ui) {
    static constexpr const char* RANKS[] = { "None", "Normal", "Super", "Ultra" };

    auto menu = ui.menu("Edit Partners");
    if (!menu) {
        return;
    }
    for (s32 id = 1; id < ARRAY_COUNT(gPlayerData.partners); id++) {
        PartnerData& partner = gPlayerData.partners[id];
        s32 rank = partner.enabled ? partner.level : -1;

        if (ui.choice(ui.msg(gPartnerPopupProperties[id].nameMsg), rank, RANKS, -1)) {
            bool joined = !partner.enabled && rank >= 0;
            partner.enabled = rank >= 0;
            partner.level = MAX(rank, 0);
            if (joined) {
                switch_to_partner(id);
            }
        }
    }
}

static void cheats_menu(Ui& ui) {
    auto menu = ui.menu("Cheats");
    if (!menu) {
        return;
    }
    ui.toggle("God Mode", Cheats[DEBUG_CHEAT_GOD_MODE]);
    if (ui.toggle("Speed Mode", Cheats[DEBUG_CHEAT_SPEED_MODE])) {
        bool enabled = Cheats[DEBUG_CHEAT_SPEED_MODE];
        gPlayerStatus.walkSpeed = enabled ? 6.0f : 2.0f;
        gPlayerStatus.runSpeed = enabled ? 12.0f : 4.0f;
        gGameStatus.debugEnemyContact = enabled ? DEBUG_CONTACT_CANT_TOUCH : DEBUG_CONTACT_NONE;
    }
    ui.toggle("Fly With L", Cheats[DEBUG_CHEAT_FLY]);
    ui.toggle("High Jump", Cheats[DEBUG_CHEAT_HIGH_JUMP]);
    ui.toggle("Ignore Walls", Cheats[DEBUG_CHEAT_IGNORE_WALLS]);
}

static void main_menu(Ui& ui) {
    if (ui.button("Full Restore")) {
        full_restore();
    }
    if (ui.button("Quick Save")) {
        quick_save();
    }
    if (ui.button("Quick Load")) {
        quick_load();
        ui.hide();
    }
#if DX_DEBUG_EVT_TESTS
    if (ui.button("EVT Tests")) {
        dx_debug_launch_evt_tests();
        ui.hide();
    }
#endif
    ui.separator();
    map_select_menu(ui);
    battle_select_menu(ui);
    story_menu(ui);
    sound_player_menu(ui);
    partners_menu(ui);
    inventory_menu(ui);
    collision_menu(ui);
    cheats_menu(ui);
}

void dx_debug_menu_show(void) {
    IsAvailable = true;
}

void dx_debug_filter_input(OSContPad* pad) {
    bool isCapturing =
        OpenScreen == Screen::MENU || (OpenScreen == Screen::EVT_DEBUGGER && is_evt_debugger_capturing());

    if (StepsSinceUpdate < INPUT_CAPTURE_TIMEOUT) {
        StepsSinceUpdate++;
    } else {
        isCapturing = false;
    }

    Buttons = pad->button;
    // Only one direction at a time, so that a slight diagonal doesn't change a value while moving between rows.
    if (abs(pad->stick_y) >= abs(pad->stick_x)) {
        if (pad->stick_y > STICK_THRESHOLD) {
            Buttons |= BUTTON_STICK_UP;
        } else if (pad->stick_y < -STICK_THRESHOLD) {
            Buttons |= BUTTON_STICK_DOWN;
        }
    } else if (pad->stick_x > STICK_THRESHOLD) {
        Buttons |= BUTTON_STICK_RIGHT;
    } else if (pad->stick_x < -STICK_THRESHOLD) {
        Buttons |= BUTTON_STICK_LEFT;
    }
    if (isCapturing) {
        HiddenButtons = pad->button;
        pad->stick_x = 0;
        pad->stick_y = 0;
    } else {
        HiddenButtons &= pad->button;
    }
    pad->button &= ~HiddenButtons;
}

void dx_debug_menu_main() {
    static u32 heldButtons;
    u32 pressed = Buttons & ~heldButtons;
    bool isOpen = false;

    if (!IsAvailable) {
        return;
    }
    IsAvailable = false;
    StepsSinceUpdate = 0;
    heldButtons = Buttons;

    gDPPipeSync(gMainGfxPos++);
    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    draw_banner();

    if (OpenScreen == Screen::NONE) {
        if (pressed & BUTTON_D_RIGHT) {
            OpenScreen = Screen::EVT_DEBUGGER;
        } else if (pressed & BUTTON_D_LEFT) {
            OpenScreen = Screen::MENU;
        }
    }

    if (OpenScreen == Screen::MENU) {
        isOpen = DebugUi.update("Debug Menu", Buttons, main_menu);
    } else if (OpenScreen == Screen::EVT_DEBUGGER) {
        isOpen = update_evt_debugger(Buttons);
    }
    if (!isOpen) {
        OpenScreen = Screen::NONE;
    }
}

#endif
