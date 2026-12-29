#ifndef _SCRIPT_API_COMMON_AUDIO_H_
#define _SCRIPT_API_COMMON_AUDIO_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Plays the given sound at the given model.
/// @evtapi
/// @param modelID
/// @param soundID
/// @param SoundSpatializationFlags
API_CALLABLE(PlaySoundAtModel);

/// Plays the given sound at the given collider.
/// @evtapi
/// @param colliderID
/// @param soundID
/// @param SoundSpatializationFlags
API_CALLABLE(PlaySoundAtCollider);

/// @evtapi
/// @param npcID
/// @param soundID
/// @param flags
API_CALLABLE(PlaySoundAtNpc);

/// @evtapi
/// @param npcID
/// @param soundID
/// @param flags
API_CALLABLE(PlaySoundAtEnemy);

/// @evtapi
/// @param soundID
/// @param flags
API_CALLABLE(PlaySoundAtPlayer);

/// @evtapi
API_CALLABLE(PollMusicEvents);

/// @evtapi
/// @param musicEventList
API_CALLABLE(RegisterMusicEvents);

/// @evtapi
/// @param musicPlayer
/// @param fadeTime
API_CALLABLE(FadeOutMusic);

/// Plays a [song](/papermario-dx/audio/songs/#playing-the-song). For normal map music, use player `0`, variation
/// `0`, and `VOL_LEVEL_FULL`.
/// @evtapi
/// @param musicPlayer
/// @param songID
/// @param variation
/// @param volume
API_CALLABLE(SetMusic);

/// @evtapi
/// @param musicPlayer
/// @param songID
/// @param variation
/// @param fadeTime
/// @param fadeStartVolume
/// @param fadeEndVolume
API_CALLABLE(FadeInMusic);

/// @evtapi
/// @param playerIndex
API_CALLABLE(EnableMusicProximityMix);

/// @evtapi
/// @param playerIndex
/// @param mix
/// @param state
API_CALLABLE(AdjustMusicProximityMix);

/// Adjusts the proximity mix as the player enters or leaves a configured area.
/// This function runs indefinitely and should be called from a thread.
/// `trigger` points to a `MusicProximityTrigger`.
/// @evtapi
/// @param trigger
API_CALLABLE(MonitorMusicProximityTrigger);

/// @evtapi
/// @param trackVolSet
API_CALLABLE(SetTrackVolumes);

/// @evtapi
API_CALLABLE(PopSong);

/// @evtapi
/// @param songID
/// @param variation
API_CALLABLE(PushSong);

/// @evtapi
API_CALLABLE(PopBattleSong);

/// @evtapi
API_CALLABLE(PushBattleSong);

/// @evtapi
/// @param songID
/// @param variation
API_CALLABLE(SetBattleSong);

/// @evtapi
/// @param time
API_CALLABLE(ClearAmbientSounds);

/// @evtapi
/// @param soundID
API_CALLABLE(PlayAmbientSounds);

/// @evtapi
/// @param soundID
API_CALLABLE(PlaySound);

/// @evtapi
/// @param soundID
/// @param volume
API_CALLABLE(PlaySoundWithVolume);

/// @evtapi
/// @param soundID
/// @param flags
/// @param x
/// @param y
/// @param z
API_CALLABLE(PlaySoundAt);

/// @evtapi
/// @param soundID
API_CALLABLE(StopSound);

/// @evtapi
/// @param soundID
API_CALLABLE(StopTrackingSoundPos);

/// @evtapi
/// @param doorSounds
API_CALLABLE(UseDoorSounds);

/// @evtapi
/// @param roomDoorSounds
API_CALLABLE(UseRoomDoorSounds);

/// @evtapi
/// @param soundID
/// @param spatializationFlags
/// @param x
/// @param y
/// @param z
API_CALLABLE(PlaySoundAtF);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
