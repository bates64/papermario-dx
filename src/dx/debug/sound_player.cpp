#include "common.h"
#if DX_DEBUG_MENU
#include "audio.h"
#include "dx/debug/menu.hpp"
#include "dx/debug/ui.hpp"
#include "message_ids.h"

static const struct {
    s32 songID;
    const char* name;
} Songs[] = {
#include "audio/debug_music_catalog.h"
};

static void stop_music() {
    bgm_set_song(0, AU_SONG_NONE, 0, 0, VOL_LEVEL_FULL);
}

static const char* song_name(s32 songID) {
    for (const auto& song : Songs) {
        if (song.songID == songID) {
            return song.name;
        }
    }
    return "???";
}

static void music_menu(Ui& ui) {
    auto menu = ui.menu("Music");
    if (!menu) {
        return;
    }
    s32 playing = gMusicControlData[0].requestedSongID;
    if (!gGameStatus.musicEnabled) {
        ui.text("Music is disabled");
    } else if (playing < 0) {
        ui.text("Stopped");
    } else {
        ui.text("Selected song: %s", song_name(playing));
    }
    for (const auto& song : Songs) {
        if (ui.button("%02lX  %s", song.songID, song.name)) {
            // Stopping first restarts the song if it's already selected.
            stop_music();
            bgm_set_song(0, song.songID, 0, 0, VOL_LEVEL_FULL);
        }
        if (ui.z_button(MSG_DebugMenu_Stop)) {
            stop_music();
        }
        if (song.songID == playing) {
            ui.set_default_focus();
        }
    }
}

void sound_player_menu(Ui& ui) {
    static u32 soundID;

    auto menu = ui.menu("Sound Player");
    if (!menu) {
        return;
    }
    ui.hex("Sound ID", soundID, 4);
    if (ui.button("Play Sound")) {
        sfx_play_sound(soundID);
    }
    if (ui.button("Stop Sound")) {
        sfx_stop_sound(soundID);
    }
    ui.separator();
    music_menu(ui);
}

#endif
