/// [Action commands](/papermario-dx/battles/action-commands/) check player input during battle moves.

#ifndef _BATTLE_ACTION_CMD_H_
#define _BATTLE_ACTION_CMD_H_

#include "common.h"
#include "hud_element.h"
#include "battle/battle.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

// standard states for action commands
// used by every command except three_chances and tidal_wave
enum {
    AC_STATE_INIT                   = 0,  // create hud elements
    AC_STATE_APPEAR                 = 1,  // hud elements move into position
    AC_STATE_START                  = 10, // begin listening for input
    AC_STATE_ACTIVE                 = 11, // responding to player input
    AC_STATE_DISPOSE                = 12, // delay and disappear
};

enum ActionCommandDifficulty {
    AC_DIFFICULTY_0                 = 0, // easiest
    AC_DIFFICULTY_1                 = 1, // very easy
    AC_DIFFICULTY_2                 = 2, // easy
    AC_DIFFICULTY_3                 = 3, // standard
    AC_DIFFICULTY_4                 = 4, // harder
    AC_DIFFICULTY_5                 = 5, // hard
    AC_DIFFICULTY_6                 = 6, // very hard
    AC_DIFFICULTY_7                 = 7, // hardest
};

enum MashMeterColorModes {
    MASH_METER_MODE_BLINK           = -1,
    MASH_METER_MODE_MULTI_COLOR     = 0,
    MASH_METER_MODE_ONE_COLOR       = 1,
};

enum ActionCommandModes {
    AC_MODE_TUTORIAL_BLOCK          = -1,
    AC_MODE_NOT_LEARNED             = 0,
    AC_MODE_LEARNED                 = 1,
    AC_MODE_TUTORIAL                = 2,
    AC_MODE_TUTORIAL_WAIT_INPUT     = 3,
};

// Variants and states passed through the action-command overlay interface.
enum {
    ACV_BOMB_BASIC                  = 0,
    ACV_BOMB_SUPER                  = 1,
    ACV_BOMB_ULTRA                  = 2,
};

enum {
    ACV_SLAM_BOMBETTE               = 0,
    ACV_SLAM_WATT                   = 1,
};

enum {
    ACV_SMACK_HAND                  = 0,
    ACV_SMACK_FAN                   = 1,
};

enum {
    ACV_THREE_CHANCES_WATER_BLOCK   = 0,
    ACV_THREE_CHANCES_TURBO_CHARGE  = 1,
    ACV_THREE_CHANCES_CLOUD_NINE    = 2,
};

enum {
    ACV_WHIRLWIND_HUFF              = 0,
    ACV_WHIRLWIND_BUZZAR            = 1,
};

enum {
    SPINY_SURGE_RESET              = -1,
    SPINY_SURGE_NONE               = 0,
    SPINY_SURGE_HOLD               = 1,
    SPINY_SURGE_THROW              = 2,
    SPINY_SURGE_IGNORE             = 3,
};

// Timeout duration for the leech action command, in frames.
#define AC_LEECH_MAX_TIME 32767

typedef void (*ActionCommandCallback)(void);

typedef struct ActionCommandInterface {
    /* 0x00 */ s32 id;
    /* 0x04 */ ApiFunc init;
    /* 0x08 */ ApiFunc start;
    /* 0x0C */ ActionCommandCallback update;
    /* 0x10 */ ActionCommandCallback draw;
    /* 0x14 */ ActionCommandCallback free;
} ActionCommandInterface; // size = 0x18

void reset_action_command_overlay(void);

#define ACTION_COMMAND_EXPORT_NAME "gActionCommand"
#define OVL_DEF_ACTION_CMD(commandID) \
    export const ActionCommandInterface gActionCommand = { \
        .id = (commandID), \
        .init = init, \
        .start = start, \
        .update = update, \
        .draw = draw, \
        .free = destroy, \
    }

extern const ActionCommandInterface gActionCommand;

#define AC_QUALITY_FAILED -1

// mash meter has 100 units for each 1%
#define ONE_PCT_MASH    100

// mash meter goes up to 100%
#define MAX_MASH_PCT    100

// total number of units in the mash meter
#define MAX_MASH_UNITS  (MAX_MASH_PCT * ONE_PCT_MASH)

#define SCALE_BY_PCT(x, pct)            ((x) * (pct) / 100)
#define PCT_TO_TABLE_IDX(table, pct)    ((pct) / (ONE_PCT_MASH / ARRAY_COUNT(table)))
#define PCT_TO_TABLE_RATE(table, pct)   (table[PCT_TO_TABLE_IDX(table, pct)])

typedef struct ActionCommandStatus {
    /* 0x00 */ s32 workerID;
    /* 0x04 */ HudElemID hudElemIDs[16];
    /* 0x44 */ s16 meterFillLevel; // 0 to MAX_MASH_UNITS
    /* 0x46 */ s16 escapeThreshold;
    /* 0x48 */ s16 meterFillWidth; // X100
    /* 0x4A */ s16 actionCommandID;
    /* 0x4C */ s16 state;
    /* 0x4E */ s16 prepareTime;
    /* 0x50 */ s16 difficulty; // see enum: ActionCommandDifficulty
    /* 0x52 */ s16 duration;
    /* 0x54 */ s16 stateTimer;
    /* 0x56 */ s16 hudPosX;
    /* 0x58 */ s16 hudPosY;
    /* 0x5A */ s16 escapeChance; // used by air_lift (via AirLiftChance), break_free (30), and flee (random 0-1).
    /* 0x5C */ union {
    /*      */     struct {
    /*      */         s8 unk_5C;
    /*      */         s8 unk_5D;
    /*      */     } any;
    /*      */     struct {
    /*      */         b8 holdingLeft;
    /*      */     } airRaid;
    /*      */     struct {
    /*      */         s8 dir;
    /*      */     } breakFree;
    /*      */     struct {
    /*      */         b8 holdingLeft;
    /*      */     } fireShell;
    /*      */     struct {
    /*      */         s8 dir;
    /*      */         s8 drainDelay; // only found in unused variant
    /*      */     } flee;
    /*      */     struct {
    /*      */         b8 holdingLeft;
    /*      */     } smack;
    /*      */     struct {
    /*      */         s8 tossState;
    /*      */     } spinySurge;
    /*      */     struct {
    /*      */         b8 holdingLeft;
    /*      */     } spook;
    /*      */     struct {
    /*      */         b8 draining;
    /*      */     } squirt;
    /*      */     struct {
    /*      */         b8 hadCorrectTiming;
    /*      */         s8 time;
    /*      */     } threeChances;
    /*      */     struct {
    /*      */         s8 prevButton;
    /*      */         s8 inputCount;
    /*      */     } tidalWave;
    /* 0x5C */ };
    /* 0x5E */ s8 autoSucceed;
    /* 0x5F */ b8 hammerMissedStart;
    /* 0x60 */ b8 wrongButtonPressed;
    /* 0x61 */ b8 showHud;
    /* 0x62 */ b8 playHammerSounds;
    /* 0x63 */ PAD(1);
    /* 0x64 */ union {
    /*      */     s16 variation; // used to select different variants of an action command
    /*      */     s16 statusChance; // chance of applying special status; higher values make mashing easier
    /* 0x64 */ };
    /* 0x66 */ s16 thresholdMoveDir;
    /* 0x68 */ b16 isMeterFilled;
    /* 0x6A */ b16 berserkerEnabled;
    /* 0x6C */ s16 hudPrepareTime;
    /* 0x6E */ b16 hitsTakenIsMax;
    /* 0x70 */ s16 lookBackCounter;
    /* 0x72 */ s16 wrongInputFrameCounter;
    /* 0x74 */ s16 mashMeterCutoffs[6]; // upper bounds for each interval
    /* 0x80 */ s8 mashMeterNumIntervals;
    /* 0x81 */ PAD(3);
} ActionCommandStatus;

extern ActionCommandStatus gActionCommandStatus;

extern HudScript HES_100pct;
extern HudScript HES_AButton;
extern HudScript HES_AButtonDown;
extern HudScript HES_BButton;
extern HudScript HES_BButtonHeld;
extern HudScript HES_BlueMeter;
extern HudScript HES_CDownButtonHeld;
extern HudScript HES_FillGaugeResult;
extern HudScript HES_MashAButton;
extern HudScript HES_MashBButton1;
extern HudScript HES_PressAButton;
extern HudScript HES_PressBButton;
extern HudScript HES_PressCDownButton;
extern HudScript HES_RightOn;
extern HudScript HES_RunningAway;
extern HudScript HES_RunAwayOK;
extern HudScript HES_StickHoldLeft;
extern HudScript HES_StickMashLeft;
extern HudScript HES_StickNeutral;
extern HudScript HES_StickTapNeutral;
extern HudScript HES_TimingBar1Chance;
extern HudScript HES_TimingBar3Chances;
extern HudScript HES_TimingCharge1;
extern HudScript HES_TimingCharge2;
extern HudScript HES_TimingCharge3;
extern HudScript HES_TimingCharge4a;
extern HudScript HES_TimingCharge4b;
extern HudScript HES_TimingCharge4c;
extern HudScript HES_TimingOK;
extern HudScript HES_TimingMiss;
extern HudScript HES_TimingReady;
extern HudScript HES_TimingWait;

void action_command_init_status(void);
void action_command_free(void);
void unload_action_command(void);
void create_action_command_ui_worker(void);
void increment_action_command_attempt_count(void);
void increment_action_command_success_count(void);

void draw_mash_meter_multicolor_with_divisor(s32 posX, s32 posY, s32 fillValue, s32 divisor);
void draw_mash_meter_blink(s32 posX, s32 posY, s32 fillValue);
void draw_mash_meter_multicolor(s32 posX, s32 posY, s32 fillValue);
void draw_mash_meter_mode_with_divisor(s32 posX, s32 posY, s32 fillValue, s32 divisor, s32 colorMode);
void draw_mash_meter_blink_with_divisor(s32 posX, s32 posY, s32 fillValue, s32 divisor);
s32 adjust_action_command_difficulty(s32 arg0);
s32 check_block_input(s32 buttonMask);

/// Unloads the previous command and loads the overlay registered for the given [`ActionCommand`].
/// @evtapi
/// @param commandID
API_CALLABLE(LoadActionCommand);

/// Initializes the loaded command before [`StartActionCommand`]. The `init` callback determines which arguments to
/// pass.
/// @evtapi
/// @param ...
API_CALLABLE(InitActionCommand);

/// Starts the initialized command. The `start` callback determines the arguments.
/// The move script continues while the command checks input. Read the result after the input window closes.
/// @evtapi
/// @param ...
API_CALLABLE(StartActionCommand);

/// Overrides the difficulty table after initialization. Pass a pointer to an `s32` array indexed by
/// [`ActionCommandDifficulty`].
/// @evtapi
/// @param table
API_CALLABLE(SetActionDifficultyTable);

/// Sets the number of meter intervals and their upper bounds. Pass all five cutoffs, with zeroes for unused
/// intervals.
/// @evtapi
/// @param intervalCount
/// @param cutoff1
/// @param cutoff2
/// @param cutoff3
/// @param cutoff4
/// @param cutoff5
API_CALLABLE(SetupMashMeter);

/// Writes the raw action quality to `outQuality`. Negative values indicate failure, zero means pending, and
/// positive values indicate success.
/// @evtapi
/// @param outQuality
API_CALLABLE(GetSmashActionQuality);

/// Sets the raw quality read by [`GetSmashActionQuality`] and [`GetMashActionQuality`]. This leaves the
/// [`ActionResult`] value unchanged.
/// @evtapi
/// @param quality
API_CALLABLE(SetActionSuccess);

/// Sets the battle action command mode. Pass a value from [`ActionCommandModes`].
/// @evtapi
/// @param mode
API_CALLABLE(SetActionCommandMode);

/// Writes the current mode from [`ActionCommandModes`] to `outMode`.
/// @evtapi
/// @param outMode
API_CALLABLE(GetActionCommandMode);

/// Sets the delay in frames before the HUD slides into view for commands that use a preparation timer.
/// @evtapi
/// @param frames
API_CALLABLE(SetActionHudPrepareTime);

/// Writes the automatic success flag to `outEnabled`.
/// @evtapi
/// @param outEnabled
API_CALLABLE(GetCommandAutoSuccess);

/// Pass `true` to enable automatic success for commands that support it, or `false` to restore normal input
/// checks.
/// @evtapi
/// @param enabled
API_CALLABLE(SetCommandAutoSuccess);

/// Clears [`BS_FLAGS1_4000`] so a pending action tip can appear outside tutorial mode.
/// @evtapi
API_CALLABLE(func_802693F0);

/// Stops the command, then stops the charge sound and closes the tip on the next frame.
/// Has no effect on [`ACTION_COMMAND_WHIRLWIND`] or [`ACTION_COMMAND_STOP_LEECH`].
/// @evtapi
API_CALLABLE(InterruptActionCommand);

/// Stops the command even during [`ACTION_COMMAND_WHIRLWIND`] or [`ACTION_COMMAND_STOP_LEECH`]. Closes the tip on
/// the next frame.
/// @evtapi
API_CALLABLE(InterruptLeechActionCommand);

/// Pass `true` to show the action command HUD or `false` to hide it.
/// @evtapi
/// @param visible
API_CALLABLE(ShowActionHud);

/// Writes the same raw quality as [`GetSmashActionQuality`], including negative values on failure.
/// @evtapi
/// @param outQuality
API_CALLABLE(GetMashActionQuality);

/// Writes the [`ActionResult`] value to `outResult`. This distinguishes an early press from a missed input.
/// @evtapi
/// @param outResult
API_CALLABLE(GetJumpActionQuality);

/// Sets the [`ActionResult`] value read by [`GetJumpActionQuality`]. This leaves action quality unchanged.
/// @evtapi
/// @param result
API_CALLABLE(SetActionResult);

/// Writes the [`BlockResult`] value for the defensive input to `outResult`.
/// @evtapi
/// @param outResult
API_CALLABLE(GetBlockResult);

/// Writes the current progress to `outProgress`. The command defines the units and range.
/// @evtapi
/// @param outProgress
API_CALLABLE(GetActionProgress);

/// Sets the progress value read by [`GetActionProgress`]. This does not recalculate the result tier.
/// @evtapi
/// @param progress
API_CALLABLE(SetActionProgress);

/// Writes the reward tier reached at the current meter thresholds to `outTier`.
/// @evtapi
/// @param outTier
API_CALLABLE(GetActionResultTier);

/// Sets the result tier without changing the progress value.
/// @evtapi
/// @param tier
API_CALLABLE(SetActionResultTier);

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#endif
