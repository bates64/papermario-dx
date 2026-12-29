#ifndef _SCRIPT_API_COMMON_PARTNERS_H_
#define _SCRIPT_API_COMMON_PARTNERS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param npcID
API_CALLABLE(ClearPartnerMoveHistory);

/// @evtapi
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetPartnerPos);

/// @evtapi
/// @param mode
API_CALLABLE(DisablePartnerAI);

/// @evtapi
API_CALLABLE(EnablePartnerAI);

/// @evtapi
API_CALLABLE(ResetPartnerAIState);

/// @evtapi
/// @param mode
API_CALLABLE(SetPartnerFollowMode);

/// @evtapi
/// @param partnerID
API_CALLABLE(BringPartnerOut);

/// @evtapi
API_CALLABLE(PutPartnerAway);

/// @evtapi
/// @param outPartnerID
API_CALLABLE(GetCurrentPartnerID);

/// @evtapi
/// @param outCanUse
API_CALLABLE(PartnerCanUseAbility);

/// @evtapi
/// @param outIsFlying
API_CALLABLE(PartnerIsFlying);

/// Enables switching to the given partner.
/// @evtapi
/// @param partnerID
/// See [`DisablePartner`].
API_CALLABLE(EnablePartner);

/// Disables switching to the given partner.
/// @evtapi
/// @param partnerID
/// See [`EnablePartner`].
API_CALLABLE(DisablePartner);

/// returns partnerID of current partner if using their ability, otherwise PARTNER_NONE
/// @evtapi
/// @param outPartnerID
API_CALLABLE(GetPartnerInUse);

/// @evtapi partnerID
/// @param outPartnerID
API_CALLABLE(SwitchToPartner);

/// @evtapi
API_CALLABLE(ForceUsePartner);

/// @evtapi
API_CALLABLE(InterruptUsePartner);

/// @evtapi
/// @param value
API_CALLABLE(SetPartnerForcedFollowMode);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
