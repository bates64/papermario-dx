#ifndef _SCRIPT_API_BATTLE_MESSAGES_H_
#define _SCRIPT_API_BATTLE_MESSAGES_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param messageIndex
/// @param duration
API_CALLABLE(ShowMessageBox);

/// @evtapi
/// @param messageIndex
/// @param duration
/// @param varValue
API_CALLABLE(ShowVariableMessageBox);

/// @evtapi
/// @param outResult
API_CALLABLE(IsMessageBoxDisplayed);

/// @evtapi
API_CALLABLE(WaitForMessageBoxDone);

/// @evtapi
API_CALLABLE(ForceCloseMessageBox);

/// @evtapi
/// @param duration
API_CALLABLE(SetMessageBoxDuration);

/// @evtapi
/// @param messageID
/// @param actorID
/// @param partIndex
/// @param talkAnim
/// @param idleAnim
API_CALLABLE(ActorSpeak);

/// @evtapi
/// @param actorID
/// @param partIndex
/// @param talkAnim
/// @param idleAnim
API_CALLABLE(EndActorSpeech);

/// @evtapi
/// @param messageID
/// @evtout LVar0 selectedIndex
API_CALLABLE(ShowBattleChoice);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
