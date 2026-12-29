#ifndef _SCRIPT_API_COMMON_ITEMS_H_
#define _SCRIPT_API_COMMON_ITEMS_H_

#include "common_structs.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

/// @evtapi
/// @evtout LVar0 choiceStatus
/// @evtout LVar1 selectedKeyItemSlot
API_CALLABLE(ShowKeyChoicePopup);

/// @evtapi
/// @evtout LVar0 choiceStatus
/// @evtout LVar1 selectedKeyItemSlot
API_CALLABLE(ShowConsumableChoicePopup);

/// @evtapi
/// @param keyItemSlot
API_CALLABLE(RemoveKeyItemAt);

/// @evtapi
/// @param itemSlot
API_CALLABLE(RemoveItemAt);

/// @evtapi
API_CALLABLE(CloseChoicePopup);

/// @evtapi
/// @param itemID
/// @param outHasItem
API_CALLABLE(HasItem);

/// `outName` receives either a `MsgID` or a message pointer from `gItemTable`.
/// @evtapi
/// @param itemID
/// @param outName
API_CALLABLE(GetItemName);

/// Converts a player's position to the corresponding hand position used when
/// holding, giving, or receiving an item.
/// Each parameter is both input and output: pass the player position in and get
/// the corresponding hand position back.
///
/// @evtapi
/// @param posX
/// @param posY
/// @param posZ
API_CALLABLE(AddPlayerHandsOffset);

/// @evtapi
/// @param itemID
/// @param outItemSlot
API_CALLABLE(FindItem);

/// @evtapi
/// @param itemID
/// @param outItemSlot
API_CALLABLE(AddItem);

/// @evtapi
/// @param itemID
/// @param outItemSlot
API_CALLABLE(RemoveItem);

/// @evtapi
/// @param itemID
/// @param spawnX
/// @param spawnY
/// @param spawnZ
/// @param itemSpawnMode
/// @param GameFlag
/// @param none
/// @evtout LVar0 itemEntityIndex
API_CALLABLE(MakeItemEntity);

/// @evtapi
/// @param itemID
/// @param spawnX
/// @param spawnY
/// @param spawnZ
/// @param itemSpawnMode
/// @param GameFlag
/// @param none
/// @evtout LVar0 itemEntityIndex
API_CALLABLE(DropItemEntity);

/// @evtapi
/// @param itemID
/// @param spawnX
/// @param spawnY
/// @param spawnZ
/// @param itemSpawnMode
/// @param GameFlag
/// @param none
/// @evtout LVar0 itemEntityIndex
API_CALLABLE(DropResizableItemEntity);

/// @evtapi
/// @param itemEntityIndex
API_CALLABLE(RemoveItemEntity);

/// @evtapi
/// @param itemEntityIndex
/// @param X
/// @param Y
/// @param Z
API_CALLABLE(SetItemPos);

/// @evtapi
/// @param itemEntityIndex
/// @param outX
/// @param outY
/// @param outZ
API_CALLABLE(GetItemPos);

/// @evtapi
/// @param itemEntityIndex
/// @param flags
/// @param mode
API_CALLABLE(SetItemFlags);

/// @evtapi
/// @param itemEntityIndex
/// @param alpha
API_CALLABLE(SetItemAlpha);

/// @evtapi
/// @param deltaCoins
/// @evtout LVar0 numCoins
API_CALLABLE(AddCoin);

/// @evtapi
/// @param deltaStarPoints
/// @evtout LVar0 numStarPoints
API_CALLABLE(AddStarPoints);

/// @evtapi
/// @param deltaStarPieces
/// @evtout LVar0 numStarPieces
API_CALLABLE(AddStarPieces);

/// @evtapi
/// @param itemID
/// @param bonusHP
/// @param bonusFP
API_CALLABLE(GetItemPower);

/// @evtapi
/// @param itemID
/// @param showInBattle
/// @param messageBoxFlags
API_CALLABLE(ShowGotItem);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
