#ifndef _SCRIPT_API_BATTLE_ITEMS_H_
#define _SCRIPT_API_BATTLE_ITEMS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @param outResult
/// @param damageType
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(ItemDamageEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param status
/// @param statusChance
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(ItemAfflictEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param debuffType
/// @param spookChance
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(ItemSpookEnemy);

/// @evtapi
/// @param outResult
/// @param damageType
/// @param debuffType
/// @param damageAmount
/// @param flagsModifier
API_CALLABLE(ItemCheckHit);

/// @evtapi
/// Grants Refund coins for the current item and shows its HUD icon.
/// Only one refund may be active; finish GiveRefundCleanup before starting another.
/// @evtout LVar0 time to wait for coin spawns (zero if no refund)
API_CALLABLE(GiveRefund);

/// @evtapi
/// Removes the current refund icon. Call before changing the current item.
API_CALLABLE(GiveRefundCleanup);

/// @evtapi
/// @evtout LVar0 itemScript
/// @evtout LVar1 success
API_CALLABLE(LoadItemScript);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
