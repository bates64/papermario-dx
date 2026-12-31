#pragma once

#include "common.h"

class Ui;

void battle_select_menu(Ui& ui);
void collision_menu(Ui& ui);
void inventory_menu(Ui& ui);
void map_select_menu(Ui& ui);
void sound_player_menu(Ui& ui);

/// Runs one frame of the EVT script debugger. Returns false when it closes.
bool update_evt_debugger(u32 buttons);

/// Whether the EVT script debugger takes input from the game while it's open.
bool is_evt_debugger_capturing();

void draw_banner();

/// The English name of an area, or an empty string. Ignores anything in `id` after the area.
const char* area_name(const char* id);

/// Ends any battle at once, as if the player had won.
void force_end_battle();

const char* story_progress_name(s32 value);
