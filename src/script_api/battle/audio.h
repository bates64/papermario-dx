#ifndef _SCRIPT_API_BATTLE_AUDIO_H_
#define _SCRIPT_API_BATTLE_AUDIO_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param actorID
/// @param soundID
API_CALLABLE(PlaySoundAtActor);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param soundID
API_CALLABLE(PlaySoundAtPart);

/// @evtapi
/// @param actorID
API_CALLABLE(ResetAllActorSounds);

/// @evtapi
/// @param actorID
/// @param soundType
/// @param sound1
/// @param sound2
API_CALLABLE(SetActorSounds);

/// @evtapi
/// @param actorID
/// @param soundType
/// @param sound1
/// @param sound2
API_CALLABLE(ResetActorSounds);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param soundType
/// @param sound1
/// @param sound2
API_CALLABLE(SetPartSounds);

/// @evtapi
/// @param actorID
/// @param index
/// @param soundID
API_CALLABLE(PlayLoopingSoundAtActor);

/// @evtapi
/// @param actorID
/// @param index
API_CALLABLE(StopLoopingSoundAtActor);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
