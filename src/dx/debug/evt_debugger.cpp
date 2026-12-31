#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/menu.hpp"
#include "dx/debug/text.hpp"
#include "dx/debug/ui.hpp"

#include <bit>
#include <string.h>

extern "C" ScriptList* gCurrentScriptListPtr;

constexpr s32 ROW_HEIGHT = 15;
constexpr s32 ROWS = 10;
constexpr s32 PADDING_X = 10;
constexpr s32 PADDING_Y = 4;
constexpr s32 ROWS_Y = 60;
constexpr s32 HEADER_Y = ROWS_Y - 22;
constexpr s32 INFO_X = 26;
constexpr s32 INFO_WIDTH = 212;
constexpr s32 COLUMN_WIDTH = 106;
constexpr s32 MENU_X = 242;
constexpr s32 MENU_WIDTH = 72;

constexpr s32 OP_X = INFO_X + 18;
constexpr s32 ARG_WIDTH = 55;
constexpr s32 MAX_LINES = 1024;

enum AttachedOption {
    OPTION_BREAK,
    OPTION_STEP_ONCE,
    OPTION_STEP_OVER,
    OPTION_VIEW,
    OPTION_FORMAT,
    OPTION_COUNT,
};

enum ValueFormat {
    FORMAT_RAW,
    FORMAT_INT,
    FORMAT_FIXED,
    FORMAT_FLOAT,
    FORMAT_COUNT,
};

static constinit Ui DebuggerUi;

static s32 ScriptIDs[MAX_SCRIPTS];
static s32 ScriptCount;
static bool IsScriptMenuOpen;

// 0 if not attached.
static s32 AttachedID;
static bool GameHasInput;
static u32 HeldButtons;
static s32 SelectedOption;
static bool ShowDisasm;
static s32 Format = FORMAT_RAW;
static s32 FirstLine;
static s32 PrevVars[ARRAY_COUNT(Evt::varTable)];
static s32 PrevTemps[ARRAY_COUNT(Evt::functionTemp)];

static const char* opcode_name(s32 opcode) {
    switch (opcode) {
        case EVT_OP_END:
            return "End";
        case EVT_OP_RETURN:
            return "Return";
        case EVT_OP_LABEL:
            return "Label";
        case EVT_OP_GOTO:
            return "Goto";
        case EVT_OP_LOOP:
            return "Loop";
        case EVT_OP_END_LOOP:
            return "EndLoop";
        case EVT_OP_BREAK_LOOP:
            return "BreakLoop";
        case EVT_OP_CONTINUE_LOOP:
            return "ContinueLoop";
        case EVT_OP_RETRY_LOOP:
            return "RetryLoop";
        case EVT_OP_WAIT_FRAMES:
            return "Wait";
        case EVT_OP_WAIT_SECS:
            return "WaitSecs";
        case EVT_OP_IF_EQ:
            return "If EQ";
        case EVT_OP_IF_NE:
            return "If NE";
        case EVT_OP_IF_LT:
            return "If LT";
        case EVT_OP_IF_GT:
            return "If GT";
        case EVT_OP_IF_LE:
            return "If LE";
        case EVT_OP_IF_GE:
            return "If GE";
        case EVT_OP_IF_RANGE:
            return "IfRange";
        case EVT_OP_IF_NOT_RANGE:
            return "IfNotRange";
        case EVT_OP_IF_FLAG:
            return "If AND";
        case EVT_OP_IF_NOT_FLAG:
            return "If NAND";
        case EVT_OP_ELSE:
            return "Else";
        case EVT_OP_END_IF:
            return "EndIf";
        case EVT_OP_SWITCH:
            return "Switch";
        case EVT_OP_SWITCH_CONST:
            return "SwitchConst";
        case EVT_OP_CASE_EQ:
            return "Case EQ";
        case EVT_OP_CASE_NE:
            return "Case NE";
        case EVT_OP_CASE_LT:
            return "Case LT";
        case EVT_OP_CASE_GT:
            return "Case GT";
        case EVT_OP_CASE_LE:
            return "Case LE";
        case EVT_OP_CASE_GE:
            return "Case GE";
        case EVT_OP_CASE_DEFAULT:
            return "Default";
        case EVT_OP_CASE_OR_EQ:
            return "CaseOR EQ";
        case EVT_OP_CASE_AND_EQ:
            return "CaseAND EQ";
        case EVT_OP_CASE_FLAG:
            return "Case AND";
        case EVT_OP_END_CASE_GROUP:
            return "EndCaseGroup";
        case EVT_OP_CASE_RANGE:
            return "Case Range";
        case EVT_OP_BREAK_SWITCH:
            return "BreakSwitch";
        case EVT_OP_END_SWITCH:
            return "EndSwitch";
        case EVT_OP_SET:
            return "Set";
        case EVT_OP_SET_CONST:
            return "SetConst";
        case EVT_OP_SETF:
            return "SetF";
        case EVT_OP_ADD:
            return "Add";
        case EVT_OP_SUB:
            return "Sub";
        case EVT_OP_MUL:
            return "Mul";
        case EVT_OP_DIV:
            return "Div";
        case EVT_OP_MOD:
            return "Mod";
        case EVT_OP_ADDF:
            return "AddF";
        case EVT_OP_SUBF:
            return "SubF";
        case EVT_OP_MULF:
            return "MulF";
        case EVT_OP_DIVF:
            return "DivF";
        case EVT_OP_NEG:
            return "Neg";
        case EVT_OP_NEGF:
            return "NegF";
        case EVT_OP_ABS:
            return "Abs";
        case EVT_OP_ABSF:
            return "AbsF";
        case EVT_OP_SIGN:
            return "Sign";
        case EVT_OP_SIGNF:
            return "SignF";
        case EVT_OP_MIN:
            return "Min";
        case EVT_OP_MINF:
            return "MinF";
        case EVT_OP_MAX:
            return "Max";
        case EVT_OP_MAXF:
            return "MaxF";
        case EVT_OP_CLAMP:
            return "Clamp";
        case EVT_OP_CLAMPF:
            return "ClampF";
        case EVT_OP_USE_BUF:
            return "UseBuf";
        case EVT_OP_BUF_READ:
            return "BufRead";
        case EVT_OP_BUF_PEEK:
            return "BufPeek";
        case EVT_OP_USE_FBUF:
            return "UseFBuf";
        case EVT_OP_FBUF_READ:
            return "FBufRead";
        case EVT_OP_FBUF_PEEK:
            return "FBufPeek";
        case EVT_OP_MEM_GET:
            return "MemGet";
        case EVT_OP_MEM_SET:
            return "MemSet";
        case EVT_OP_USE_ARRAY:
            return "UseArray";
        case EVT_OP_USE_FLAGS:
            return "UseFlags";
        case EVT_OP_MALLOC_ARRAY:
            return "MallocArray";
        case EVT_OP_BITWISE_AND:
            return "AND";
        case EVT_OP_BITWISE_AND_CONST:
            return "AND Const";
        case EVT_OP_BITWISE_OR:
            return "OR";
        case EVT_OP_BITWISE_OR_CONST:
            return "OR Const";
        case EVT_OP_CALL:
            return "Call";
        case EVT_OP_EXEC:
            return "Exec";
        case EVT_OP_EXEC_GET_ID:
            return "ExecGetID";
        case EVT_OP_EXEC_WAIT:
            return "ExecWait";
        case EVT_OP_BIND_TRIGGER:
            return "BindTrigger";
        case EVT_OP_UNBIND:
            return "Unbind";
        case EVT_OP_KILL_SCRIPT:
            return "KillScript";
        case EVT_OP_JUMP:
            return "Jump";
        case EVT_OP_SET_PRIORITY:
            return "SetPriority";
        case EVT_OP_SET_TIMESCALE:
            return "SetTimescale";
        case EVT_OP_SET_GROUP:
            return "SetGroup";
        case EVT_OP_BIND_ITEM_PROMPT:
            return "BindItemPrompt";
        case EVT_OP_SUSPEND_GROUP:
            return "SuspendGroup";
        case EVT_OP_RESUME_GROUP:
            return "ResumeGroup";
        case EVT_OP_SUSPEND_OTHERS:
            return "SuspendOthers";
        case EVT_OP_RESUME_OTHERS:
            return "ResumeOthers";
        case EVT_OP_SUSPEND_SCRIPT:
            return "SuspendScript";
        case EVT_OP_RESUME_SCRIPT:
            return "ResumeScript";
        case EVT_OP_IS_SCRIPT_RUNNING:
            return "IsScriptRunning";
        case EVT_OP_THREAD:
            return "Thread";
        case EVT_OP_END_THREAD:
            return "EndThread";
        case EVT_OP_CHILD_THREAD:
            return "ChildThread";
        case EVT_OP_END_CHILD_THREAD:
            return "EndChildThread";
        case EVT_OP_AWAIT_CHILDREN:
            return "AwaitChildren";
        case EVT_OP_AWAIT_SCRIPT:
            return "AwaitScript";
        case EVT_OP_DEBUG_PRINT_VAR:
            return "PrintVar";
        case EVT_OP_DEBUG_BREAKPOINT:
            return "Breakpoint";
        case EVT_OP_EXPECT_ARGS:
            return "ExpectArgs";
        case EVT_OP_FINALLY:
            return "Finally";
        case EVT_OP_EVAL:
            return "Eval";
        case EVT_OP_EVALF:
            return "EvalF";
        case EVT_OP_INVOKE:
            return "Invoke";
        case EVT_OP_INVOKEF:
            return "InvokeF";
        case EVT_OP_IF_EVAL:
            return "IfEval";
        case EVT_OP_IF_NOT_EVAL:
            return "IfNotEval";
        case EVT_OP_IF_EVALF:
            return "IfEvalF";
        case EVT_OP_IF_NOT_EVALF:
            return "IfNotEvalF";
        case EVT_OP_LERP:
            return "Lerp";
        case EVT_OP_END_LERP:
            return "EndLerp";
        default:
            return nullptr;
    }
}

static void set_paused(Evt& script, bool paused) {
    script.debugPaused = paused;
    script.debugStep = DEBUG_EVT_STEP_NONE;
}

static void capture_vars(const Evt& script) {
    memcpy(PrevVars, script.varTable, sizeof(PrevVars));
    memcpy(PrevTemps, script.functionTemp, sizeof(PrevTemps));
}

static void attach(Evt& script) {
    AttachedID = script.id;
    GameHasInput = true;
    FirstLine = 0;
    script.debugStep = DEBUG_EVT_STEP_NONE;
    capture_vars(script);
}

static void find_scripts() {
    ScriptCount = 0;
    for (const Evt* script : *gCurrentScriptListPtr) {
        if (script != nullptr && script->stateFlags != 0) {
            ScriptIDs[ScriptCount++] = script->id;
        }
    }
}

static void set_all_paused(bool paused) {
    for (s32 i = 0; i < ScriptCount; i++) {
        Evt* script = get_script_by_id(ScriptIDs[i]);
        if (script != nullptr) {
            set_paused(*script, paused);
        }
    }
}

static void script_menu(Ui& ui, s32 id) {
    Evt* script = get_script_by_id(id);

    if (script == nullptr) {
        if (auto menu = ui.menu("Ended")) {
            IsScriptMenuOpen = true;
            ui.text("The script has ended.");
        }
        return;
    }

    auto menu = ui.menu(
        "%02X  %08lX  +%lX%s", script->groupFlags, (u32) script->ptrFirstLine,
        (u32) script->ptrCurLine - (u32) script->ptrFirstLine, script->debugPaused ? "  paused" : ""
    );
    if (!menu) {
        return;
    }
    IsScriptMenuOpen = true;
    if (ui.button("Attach")) {
        attach(*script);
        ui.hide();
    }
    if (ui.button(script->debugPaused ? "Resume" : "Break")) {
        set_paused(*script, !script->debugPaused);
    }
}

static void debugger_menu(Ui& ui) {
    // Menus are remembered by position, so the list can't change while one is open.
    if (!IsScriptMenuOpen) {
        find_scripts();
    }
    IsScriptMenuOpen = false;

    if (ui.button("Break All")) {
        set_all_paused(true);
    }
    if (ui.button("Resume All")) {
        set_all_paused(false);
    }
    ui.separator();
    for (s32 i = 0; i < ScriptCount; i++) {
        script_menu(ui, ScriptIDs[i]);
    }
}

static void draw_panel(s32 x, s32 y, s32 width, s32 rows, int style) {
    draw_box(
        0, { .defaultStyleID = style }, x - PADDING_X, y - PADDING_Y, 0, width, rows * ROW_HEIGHT + 2 * PADDING_Y, 192,
        0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, SCREEN_WIDTH, SCREEN_HEIGHT, nullptr
    );
}

static void draw_var(const char* name, s32 index, s32 value, s32 previous, s32 column, s32 row) {
    constexpr f32 MAX_VALID_FLOAT = 1e9f;
    f32 number = std::bit_cast<f32>(value);
    bool isValid = fabsf(number) < MAX_VALID_FLOAT;
    DebugText text;

    if (Format == FORMAT_FIXED) {
        number = EVT_FIXED_TO_FLOAT(value);
        isValid = value > EVT_FIXED_END && value < EVT_FIXED_CUTOFF;
    }

    if (Format == FORMAT_RAW) {
        text = DebugText::format("%s%lX  %08lX", name, index, value);
    } else if (Format == FORMAT_INT) {
        text = DebugText::format("%s%lX  %ld", name, index, value);
    } else if (isValid) {
        text = DebugText::format("%s%lX  %f", name, index, number);
    } else {
        text = DebugText::format("%s%lX  ---", name, index);
    }
    text.draw(
        INFO_X + column * COLUMN_WIDTH, ROWS_Y + row * ROW_HEIGHT, value == previous ? MSG_PAL_WHITE : MSG_PAL_GREEN
    );
}

static void draw_vars(const Evt& script) {
    for (s32 i = 0; i < ARRAY_COUNT(script.varTable); i++) {
        draw_var("LVar", i, script.varTable[i], PrevVars[i], i / 8, i % 8);
    }
    for (s32 i = 0; i < ARRAY_COUNT(script.functionTemp); i++) {
        draw_var("Temp", i, script.functionTemp[i], PrevTemps[i], i / 2, 8 + i % 2);
    }
}

static void draw_arg(s32 value, bool isDecimal, s32 x, s32 y, s32 color) {
    if (value >= LVar0 && value <= LVarF) {
        DebugText::format("LVar%lX", value - LVar0).draw(x, y, color);
    } else {
        DebugText::format(isDecimal ? "%ld" : "%08lX", value).draw(x, y, color);
    }
}

static void draw_line(const Bytecode* line, s32 index, bool isCurrent) {
    s32 opcode = EVT_CMD_OPCODE(line[0]);
    s32 argCount = EVT_CMD_ARGC(line[0]);
    const char* name = opcode_name(opcode);
    s32 y = ROWS_Y + (index - FirstLine) * ROW_HEIGHT;
    s32 color = isCurrent ? MSG_PAL_GREEN : MSG_PAL_WHITE;
    bool isDecimal = opcode == EVT_OP_LABEL || opcode == EVT_OP_GOTO || opcode == EVT_OP_LOOP
        || opcode == EVT_OP_WAIT_FRAMES || opcode == EVT_OP_WAIT_SECS;

    DebugText::format("%ld", index).draw(INFO_X, y, color);
    if (name != nullptr) {
        DebugText::format("%s", name).draw(OP_X, y, color);
    } else {
        DebugText::format("%08lX", opcode).draw(OP_X, y, color);
    }
    for (s32 i = 0; i < MIN(argCount, 2); i++) {
        draw_arg(line[1 + i], isDecimal, OP_X + ARG_WIDTH * (i + 1), y, color);
    }
    if (argCount > 2) {
        DebugText::format("...").draw(OP_X + ARG_WIDTH * 3, y, color);
    }
}

static const Bytecode* next_line(const Bytecode* line) {
    return line + 1 + EVT_CMD_ARGC(*line);
}

static void draw_disasm(const Evt& script) {
    const Bytecode* line = script.ptrFirstLine;
    s32 lineCount = 1;
    s32 currentLine = 0;

    while (EVT_CMD_OPCODE(*line) != EVT_OP_END && lineCount < MAX_LINES) {
        line = next_line(line);
        if (line == script.ptrCurLine) {
            currentLine = lineCount;
        }
        lineCount++;
    }

    // Keep a line of context around the current one.
    FirstLine = CLAMP(FirstLine, currentLine - (ROWS - 2), currentLine - 1);
    FirstLine = CLAMP(FirstLine, 0, MAX(lineCount - ROWS, 0));

    line = script.ptrFirstLine;
    for (s32 i = 0; i < MIN(FirstLine + ROWS, lineCount); i++) {
        if (i >= FirstLine) {
            draw_line(line, i, i == currentLine);
        }
        line = next_line(line);
    }
}

static void draw_info(const Evt& script) {
    draw_panel(INFO_X, HEADER_Y, INFO_WIDTH, 1, WINDOW_STYLE_20);
    DebugText::format("%s", ShowDisasm ? "Disasm" : "Vars").draw(INFO_X, HEADER_Y);
    DebugText::format("%08lX", (u32) script.ptrFirstLine).draw(INFO_X + 40, HEADER_Y);

    draw_panel(INFO_X, ROWS_Y, INFO_WIDTH, ROWS, WINDOW_STYLE_20);
    if (ShowDisasm) {
        draw_disasm(script);
    } else {
        draw_vars(script);
    }
}

static void draw_options(const Evt& script) {
    static constexpr const char* FORMATS[] = { "Raw", "Int", "Fixed", "Float" };
    DebugText labels[OPTION_COUNT] = {
        DebugText::format(script.debugPaused ? "Resume" : "Break"),
        DebugText::format("Step Once"),
        DebugText::format("Step Over"),
        DebugText::format(ShowDisasm ? "Show Vars" : "Disasm"),
        DebugText::format("Vars: %s", FORMATS[Format]),
    };

    draw_panel(MENU_X, ROWS_Y, MENU_WIDTH, OPTION_COUNT, WINDOW_STYLE_4);
    for (s32 i = 0; i < OPTION_COUNT; i++) {
        bool isSelected = !GameHasInput && i == SelectedOption;
        labels[i].draw(MENU_X, ROWS_Y + i * ROW_HEIGHT, isSelected ? MSG_PAL_GREEN : MSG_PAL_WHITE);
    }
}

static void draw_hint() {
    s32 y = ROWS_Y + (ROWS - 2) * ROW_HEIGHT;

    draw_panel(MENU_X, y, MENU_WIDTH, 2, WINDOW_STYLE_4);
    DebugText::format("D-Pad Right").draw(MENU_X, y);
    DebugText::format(GameHasInput ? "to debug" : "to play").draw(MENU_X, y + ROW_HEIGHT);
}

static void step(Evt& script, DebugEvtStep type) {
    if (!script.debugPaused) {
        set_paused(script, true);
        return;
    }
    capture_vars(script);
    script.debugStep = type;
}

static void select_option(Evt& script) {
    switch (SelectedOption) {
        case OPTION_BREAK:
            set_paused(script, !script.debugPaused);
            break;
        case OPTION_STEP_ONCE:
            step(script, DEBUG_EVT_STEP_ONCE);
            break;
        case OPTION_STEP_OVER:
            step(script, DEBUG_EVT_STEP_OVER);
            break;
        case OPTION_VIEW:
            ShowDisasm = !ShowDisasm;
            break;
        case OPTION_FORMAT:
            Format = (Format + 1) % FORMAT_COUNT;
            break;
    }
}

static void update_attached(Evt& script, u32 pressed) {
    if (pressed & BUTTON_D_RIGHT) {
        GameHasInput = !GameHasInput;
        sfx_play_sound(SOUND_MENU_NEXT);
    } else if (!GameHasInput) {
        s32 step = ((pressed & BUTTON_STICK_DOWN) != 0) - ((pressed & BUTTON_STICK_UP) != 0);

        if (step != 0) {
            SelectedOption = (SelectedOption + step + OPTION_COUNT) % OPTION_COUNT;
            sfx_play_sound(SOUND_MENU_CHANGE_SELECTION);
        }
        if (pressed & BUTTON_A) {
            sfx_play_sound(SOUND_MENU_NEXT);
            select_option(script);
        } else if (pressed & BUTTON_B) {
            sfx_play_sound(SOUND_MENU_BACK);
            AttachedID = 0;
        }
    }

    draw_info(script);
    draw_options(script);
    draw_hint();
    if (!script.debugPaused) {
        capture_vars(script);
    }
}

bool update_evt_debugger(u32 buttons) {
    u32 pressed = buttons & ~HeldButtons;
    Evt* script = get_script_by_id(AttachedID);

    HeldButtons = buttons;
    if (script != nullptr) {
        update_attached(*script, pressed);
        return true;
    }
    AttachedID = 0;
    return DebuggerUi.update("EVT Debugger", buttons, debugger_menu) || AttachedID != 0;
}

bool is_evt_debugger_capturing() {
    return AttachedID == 0 || !GameHasInput;
}

#endif
