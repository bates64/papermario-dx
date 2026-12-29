#ifndef _SCRIPT_API_COMMON_MESSAGES_H_
#define _SCRIPT_API_COMMON_MESSAGES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// Turns the NPC toward the player and waits for the [message](/papermario-dx/messages/speech/) to close. Pass `0`
/// for the default [`SpeechFlags`].
/// @evtapi
/// @param npcID
/// @param talkAnim
/// @param idleAnim
/// @param flags
/// @param messageID
API_CALLABLE(SpeakToPlayer);

/// @evtapi
/// @param npcID
/// @param talkAnim
/// @param idleAnim
/// @param flags
API_CALLABLE(EndSpeech);

/// @evtapi
/// @param npcID
/// @param talkAnim
/// @param idleAnim
/// @param flags
/// @param messageID
API_CALLABLE(ContinueSpeech);

/// @evtapi
/// @param npcID
/// @param talkAnim
/// @param idleAnim
/// @param flags
/// @param targetNpcID
/// @param messageID
API_CALLABLE(SpeakToNpc);

/// @evtapi
/// @param stringID
/// @param screenPosX
/// @param screenPosY
API_CALLABLE(ShowMessageAtScreenPos);

/// @evtapi
/// @param stringID
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(ShowMessageAtWorldPos);

/// @evtapi
/// @evtout LVar0 result
API_CALLABLE(CloseMessage);

/// @evtapi
/// @param stringID
API_CALLABLE(SwitchMessage);

/// Displays a [list of replies](/papermario-dx/messages/choices/). The first option has index `0`.
/// @evtapi
/// @param options
/// @evtout LVar0 selectedIndex
API_CALLABLE(ShowChoice);

/// @evtapi
API_CALLABLE(CloseChoice);

/// @evtapi
API_CALLABLE(CancelMessage);

/// @evtapi
/// @param messageImageList
API_CALLABLE(SetMessageImages);

/// @evtapi
/// @param value
API_CALLABLE(func_802D0C94);

/// @evtapi
/// @param stringID
/// @param messageVarIndex
API_CALLABLE(SetMessageText);

/// @evtapi
/// @param value
/// @param messageVarIndex
API_CALLABLE(SetMessageValue);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
