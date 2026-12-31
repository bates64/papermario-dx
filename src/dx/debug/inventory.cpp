#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/menu.hpp"
#include "dx/debug/ui.hpp"
#include "inventory.h"
#include "message_ids.h"

#include <span>

static constexpr const char* GEAR_RANKS[] = { "None", "Normal", "Super", "Ultra" };
static constexpr const char* STAR_BEAM_LEVELS[] = { "None", "Star Beam", "Peach Beam" };

static const char* item_name(Ui& ui, s32 itemID) {
    return itemID > ITEM_NONE && itemID < NUM_ITEMS ? ui.msg(gItemTable[itemID].nameMsg) : "-";
}

static s32 count_in(std::span<const s16> slots, s32 itemID) {
    s32 count = 0;
    for (s16 slot : slots) {
        if (slot == itemID) {
            count++;
        }
    }
    return count;
}

static b32 can_equip(s32 itemID) {
    return count_in(gPlayerData.badges, itemID) > count_in(gPlayerData.equippedBadges, itemID);
}

static void unequip_missing_badges() {
    for (s16& equipped : gPlayerData.equippedBadges) {
        if (count_in(gPlayerData.equippedBadges, equipped) > count_in(gPlayerData.badges, equipped)) {
            equipped = ITEM_NONE;
        }
    }
}

/// Returns true when a slot is changed.
static bool item_slots(Ui& ui, const char* label, std::span<s16> slots, b32 (*isChoice)(s32 itemID)) {
    bool changed = false;
    s32 number = 1;

    auto menu = ui.menu("%s", label);
    if (!menu) {
        return false;
    }
    for (s16& slot : slots) {
        if (auto picker = ui.menu("%ld  %s", number++, item_name(ui, slot))) {
            bool hasChoice = false;
            for (s32 itemID = 1; itemID < NUM_ITEMS; itemID++) {
                if (!isChoice(itemID)) {
                    continue;
                }
                hasChoice = true;
                if (ui.button("%s", item_name(ui, itemID))) {
                    slot = itemID;
                    changed = true;
                    ui.back();
                }
                if (itemID == slot) {
                    ui.set_default_focus();
                }
            }
            if (!hasChoice) {
                ui.text("Nothing to choose from");
            }
        }
        if (ui.z_button(MSG_DebugMenu_Clear)) {
            slot = ITEM_NONE;
            changed = true;
        }
    }
    return changed;
}

static void equipment(Ui& ui) {
    auto menu = ui.menu("Equipment");
    if (!menu) {
        return;
    }
    ui.choice("Boots", gPlayerData.bootsLevel, GEAR_RANKS, GEAR_RANK_NONE);
    ui.choice("Hammer", gPlayerData.hammerLevel, GEAR_RANKS, GEAR_RANK_NONE);
    if (ui.toggle("Lucky Star", gPlayerData.hasActionCommands)) {
        if (gPlayerData.hasActionCommands) {
            add_item(ITEM_LUCKY_STAR);
        } else {
            remove_item(ITEM_LUCKY_STAR);
        }
    }
    ui.choice("Star Beam", gPlayerData.starBeamLevel, STAR_BEAM_LEVELS);
}

static void stats(Ui& ui) {
    auto menu = ui.menu("Stats");
    if (!menu) {
        return;
    }
    if (ui.number("Max HP", gPlayerData.hardMaxHP, 5, 50, 5)) {
        gPlayerData.curHP = gPlayerData.curMaxHP = gPlayerData.hardMaxHP;
    }
    if (ui.number("Max FP", gPlayerData.hardMaxFP, 0, 50, 5)) {
        gPlayerData.curFP = gPlayerData.curMaxFP = gPlayerData.hardMaxFP;
    }
    ui.number("Max BP", gPlayerData.maxBP, 3, 30, 3);
    ui.number("Level", gPlayerData.level, 1, 27);
    if (ui.number("Spirits", gPlayerData.maxStarPower, 0, 7)) {
        gPlayerData.starPower = gPlayerData.maxStarPower * SP_PER_BAR;
    }
}

void inventory_menu(Ui& ui) {
    auto menu = ui.menu("Edit Inventory");
    if (!menu) {
        return;
    }
    item_slots(ui, "Items", gPlayerData.invItems, item_is_consumable);
    item_slots(ui, "Stored Items", gPlayerData.storedItems, item_is_consumable);
    item_slots(ui, "Key Items", gPlayerData.keyItems, item_is_key);
    if (item_slots(ui, "Badges", gPlayerData.badges, item_is_badge)) {
        unequip_missing_badges();
    }
    item_slots(ui, "Equipped Badges", gPlayerData.equippedBadges, can_equip);
    ui.separator();
    equipment(ui);
    stats(ui);
    ui.separator();

    bool changed = ui.number("Coins", gPlayerData.coins, 0, 999);
    changed |= ui.number("Star Points", gPlayerData.starPoints, 0, 99);
    changed |= ui.number("Star Pieces", gPlayerData.starPieces, 0, 255);
    if (changed) {
        open_status_bar_quickly();
    }
}

#endif
