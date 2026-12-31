#ifndef _DX_DEBUG_MENU_H
#define _DX_DEBUG_MENU_H

#include "common.h"
#include "dx/config.h"

/// The NPC ID of the stand-in enemy of a battle started with no enemy in the world.
#define DX_DEBUG_DUMMY_ID 0xDEAD

#if DX_DEBUG_MENU

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

typedef enum DebugCheat {
    DEBUG_CHEAT_GOD_MODE,
    DEBUG_CHEAT_SPEED_MODE,
    DEBUG_CHEAT_FLY,
    DEBUG_CHEAT_IGNORE_WALLS,
    DEBUG_CHEAT_HIGH_JUMP,
} DebugCheat;

/// Makes the menu available for the frame being drawn. Game modes that don't call this don't have the debug menu.
void dx_debug_menu_show(void);
/// Updates and draws the menu if it is available. Call this after everything else is drawn, so that nothing covers it.
void dx_debug_menu_main();
/// Records the controller for the debug menu, and removes from `pad` the input the game shouldn't see.
void dx_debug_filter_input(OSContPad* pad);
void dx_debug_console_main();
// A debug transition may free data referenced by the frame being constructed.
b32 dx_debug_consume_discard_frame(void);
void dx_debug_draw_collision();

b32 dx_debug_should_hide_models();
b32 dx_debug_is_cheat_enabled(DebugCheat cheat);

void dx_debug_set_map_info(const char* mapName, s32 entryID);
void dx_debug_set_battle_info(const char* battle, const char* stageName);

void dx_debug_begin_battle_with_ref(const char* battle, const char* stage);

enum DebugEvtStep {
    DEBUG_EVT_STEP_NONE,
    DEBUG_EVT_STEP_ONCE,
    DEBUG_EVT_STEP_OVER,
};

void dx_hashed_debug_printf(const char* filename, s32 line, const char* fmt, ...);
void dx_unhashed_debug_printf(const char* fmt, ...);

#define debug_print(text) dx_hashed_debug_printf(__FILE__,__LINE__,text)
#define debug_printf(fmt, args...) dx_hashed_debug_printf(__FILE__,__LINE__,fmt,##args)
#define debug_print_always(text) dx_unhashed_debug_printf(text)
#define debug_printf_always(fmt, args...) dx_unhashed_debug_printf(fmt,##args)

#define DebugPrint(text) Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, 0)
#define DebugPrintf(args...) VFUNC(DebugPrintf, args)
#define DebugFloatPrintf(args...) VFUNC(DebugFloatPrintf, args)

API_CALLABLE(_dxDebugIntPrintf);
#define DebugPrintf1(text) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, 0, 0, 0, 0, 0, 0, 0)
#define DebugPrintf2(text, a) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, 0, 0, 0, 0, 0, 0)
#define DebugPrintf3(text, a, b) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, 0, 0, 0, 0, 0)
#define DebugPrintf4(text, a, b, c) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, c, 0, 0, 0, 0)
#define DebugPrintf5(text, a, b, c, d) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, c, d, 0, 0, 0)
#define DebugPrintf6(text, a, b, c, d, e) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, c, d, e, 0, 0)
#define DebugPrintf7(text, a, b, c, d, e, f) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, c, d, e, f, 0)
#define DebugPrintf8(text, a, b, c, d, e, f, g) \
    Call(_dxDebugIntPrintf, __FILE__, __LINE__, text, a, b, c, d, e, f, g)

API_CALLABLE(_dxDebugFloatPrintf);
#define DebugFloatPrintf1(text) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, 0, 0, 0, 0, 0, 0, 0)
#define DebugFloatPrintf2(text, a) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, 0, 0, 0, 0, 0, 0)
#define DebugFloatPrintf3(text, a, b) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, 0, 0, 0, 0, 0)
#define DebugFloatPrintf4(text, a, b, c) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, c, 0, 0, 0, 0)
#define DebugFloatPrintf5(text, a, b, c, d) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, c, d, 0, 0, 0)
#define DebugFloatPrintf6(text, a, b, c, d, e) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, c, d, e, 0, 0)
#define DebugFloatPrintf7(text, a, b, c, d, e, f) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, c, d, e, f, 0)
#define DebugFloatPrintf8(text, a, b, c, d, e, f, g) \
    Call(_dxDebugFloatPrintf, __FILE__, __LINE__, text, a, b, c, d, e, f, g)

#ifdef _LANGUAGE_C_PLUS_PLUS
} // extern "C"
#endif

#else

#define debug_print(text)
#define debug_printf(fmt, args...)
#define debug_print_always(text)
#define debug_printf_always(fmt, args...)

#endif
#endif // _DX_DEBUG_MENU_H
