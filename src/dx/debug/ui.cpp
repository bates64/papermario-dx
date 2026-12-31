#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/ui.hpp"
#include "dx/debug/text.hpp"
#include "dx/utils.h"
#include "message_ids.h"
#include "msg.h"

constexpr s32 PANEL_X = 16;
constexpr s32 PANEL_Y = 26;
constexpr s32 PANEL_WIDTH = 228;
constexpr s32 PANEL_HEIGHT = 192;
constexpr s32 LEFT_X = PANEL_X + 10;
constexpr s32 RIGHT_X = PANEL_X + PANEL_WIDTH - 10;
constexpr s32 TITLE_Y = PANEL_Y + 4;
constexpr s32 ROWS_Y = PANEL_Y + 23;
constexpr s32 ROW_HEIGHT = 15;
constexpr s32 ARROW_WIDTH = 9;
constexpr s32 HINT_SPACING = 6;
constexpr s32 ID_SPACING = 8;
constexpr s32 DIGIT_WIDTH = 7;
constexpr s32 VISIBLE_ROWS = 11;

constexpr s32 MAX_MSG_SIZE = 0x400;

constexpr u32 ROOT_KEY = 1;
// More than MAX_WIDGETS, so that keys don't clash.
constexpr u32 KEY_MULTIPLIER = 1021;

constexpr s32 REPEAT_DELAY = 10;
constexpr s32 REPEAT_INTERVAL = 3;
constexpr s32 FAST_REPEAT_DELAY = 40;

constexpr u32 INPUT_DIRECTIONS = BUTTON_STICK_UP | BUTTON_STICK_DOWN | BUTTON_STICK_LEFT | BUTTON_STICK_RIGHT;
// Both of the buttons that open a menu.
constexpr u32 INPUT_HIDE = BUTTON_D_LEFT | BUTTON_D_RIGHT;

static DebugText arrow(s32 character) {
    // DebugText takes ASCII, which starts at 0x20.
    return DebugText::format("%c", (int) character + 0x20);
}

static void draw_with_id(const DebugText& id, DebugText label, s32 maxWidth, s32 y, s32 color) {
    s32 idWidth = id.width();

    if (idWidth > 0) {
        // An ID with no name still has to show that it's focused.
        id.draw(LEFT_X, y, color == MSG_PAL_GREEN ? MSG_PAL_GREEN : MSG_PAL_TEAL);
        idWidth += ID_SPACING;
    }
    label.fit(maxWidth - idWidth).draw(LEFT_X + idWidth, y, color);
}

static s32 row_y(s32 row) {
    return row >= 0 && row < VISIBLE_ROWS ? ROWS_Y + row * ROW_HEIGHT : -1;
}

/// Draws the label of a widget that the cursor can be on.
void Ui::draw_option(DebugText label, s32 y) const {
    if (y >= 0) {
        label.fit(RIGHT_X - LEFT_X).draw(LEFT_X, y, isFocused ? MSG_PAL_GREEN : MSG_PAL_WHITE);
    }
}

void Ui::draw_value(DebugText value, s32 y) const {
    if (y < 0) {
        return;
    }
    s32 right = RIGHT_X - ARROW_WIDTH;
    s32 left = right - value.fit((RIGHT_X - LEFT_X) * 3 / 5).width();

    value.draw(left, y, isFocused ? MSG_PAL_GREEN : MSG_PAL_WHITE);
    if (isFocused) {
        arrow(MSG_CHAR_LEFT).draw(left - ARROW_WIDTH, y);
        arrow(MSG_CHAR_RIGHT).draw(right, y);
    }
}

bool Ui::is_pressed(u32 buttons) const {
    return pressedButtons & buttons;
}

void Ui::read_buttons(u32 buttons) {
    u32 directions = buttons & INPUT_DIRECTIONS;

    newButtons = buttons & ~heldButtons;
    heldButtons = buttons;
    if (directions == 0 || newButtons & INPUT_DIRECTIONS) {
        directionFrames = 0;
    } else {
        directionFrames++;
    }

    pressedButtons = newButtons;
    if (directionFrames >= FAST_REPEAT_DELAY
        || (directionFrames >= REPEAT_DELAY && directionFrames % REPEAT_INTERVAL == 0))
    {
        pressedButtons |= directions;
    }
}

void Ui::init_menu(s32 index, u32 key, u32 title) {
    Menu& menu = menus[index];

    menu = { .key = key, .title = title, .justOpened = true };
    for (const RememberedMenu& entry : remembered) {
        if (entry.key == key) {
            menu.cursor = entry.cursor;
            menu.scroll = entry.scroll;
            break;
        }
    }
}

/// Opens the submenu at the cursor.
void Ui::open_menu(u32 title) {
    const Menu& menu = menus[depth];

    ASSERT(depth + 1 < MAX_DEPTH);
    nextDepth = depth + 1;
    init_menu(nextDepth, menu.key * KEY_MULTIPLIER + menu.cursor + 1, title);
}

DebugMenuPlace Ui::place() const {
    DebugMenuPlace place = {};

    if (isRestoring) {
        place = restoredPlace;
    } else if (openDepth >= 0) {
        place.depth = openDepth;
        place.cursor = menus[openDepth].cursor;
        for (s32 i = 0; i < openDepth; i++) {
            place.titles[i] = menus[i + 1].title;
        }
    }
    place.isOpen = isVisible;
    return place;
}

void Ui::restore(const DebugMenuPlace& place) {
    isRestoring = true;
    restoredPlace = place;
    openDepth = 0;
    init_menu(0, ROOT_KEY, 0);
    if (place.depth == 0) {
        menus[0].cursor = place.cursor;
    }
}

void Ui::remember_menu(const Menu& menu) {
    s32 index = 0;

    if (menu.hasDefaultFocus) {
        return;
    }
    while (index < MAX_REMEMBERED - 1 && remembered[index].key != menu.key) {
        index++;
    }
    for (; index > 0; index--) {
        remembered[index] = remembered[index - 1];
    }
    remembered[0] = { .key = menu.key, .cursor = menu.cursor, .scroll = menu.scroll };
}

void Ui::close_menus(s32 newDepth) {
    while (openDepth > newDepth) {
        remember_menu(menus[openDepth]);
        openDepth--;
    }
}

void Ui::move_cursor(Menu& menu) {
    s32 step = is_pressed(BUTTON_STICK_DOWN) - is_pressed(BUTTON_STICK_UP);
    s32 previous = menu.cursor;

    if (step != 0 && menu.widgetCount > 0) {
        for (s32 i = 0; i < menu.widgetCount; i++) {
            menu.cursor = (menu.cursor + step + menu.widgetCount) % menu.widgetCount;
            if (!isText[menu.cursor]) {
                break;
            }
        }
        if (menu.cursor != previous) {
            sfx_play_sound(SOUND_MENU_CHANGE_SELECTION);
        }
    }

    // Keep any text above the cursor in view.
    s32 top = menu.cursor;
    while (top > 0 && isText[top - 1]) {
        top--;
    }
    menu.scroll = MIN(menu.scroll, top);
    menu.scroll = MAX(menu.scroll, menu.cursor - VISIBLE_ROWS + 1);
}

void Ui::finish_menu(Menu& menu) {
    s32 widgetCount = widgetCounts[openDepth];

    menu.widgetCount = widgetCount;
    menu.justOpened = false;
    menu.cursor = CLAMP(menu.cursor + pageDirection * VISIBLE_ROWS, 0, MAX(widgetCount - 1, 0));
    while (menu.cursor < widgetCount - 1 && isText[menu.cursor]) {
        menu.cursor++;
    }
    menu.scroll = MIN(menu.scroll, MAX(widgetCount - VISIBLE_ROWS, 0));
}

bool Ui::is_next_drawn() const {
    const Menu& menu = menus[depth];
    s32 index = widgetCounts[depth];

    if (depth < openDepth) {
        return index == menu.cursor;
    }
    if (isRestoring) {
        // Menus are found by title.
        return true;
    }
    return !menu.justOpened && row_y(index - menu.scroll) >= 0;
}

/// Returns the y position to draw the widget at, or -1 if it's out of view.
s32 Ui::add_widget(bool text) {
    const Menu& menu = menus[depth];
    s32 index = widgetCounts[depth]++;

    isFocused = false;
    if (depth != openDepth) {
        return -1;
    }
    ASSERT(index < MAX_WIDGETS);
    isText[index] = text;
    // The cursor isn't settled until every widget has been added once.
    if (menu.justOpened) {
        return -1;
    }
    isFocused = !text && index == menu.cursor;
    return row_y(index - menu.scroll);
}

bool Ui::update_button() {
    if (!isFocused) {
        return false;
    }
    if (menus[depth].widgetCount > VISIBLE_ROWS) {
        pageDirection = is_pressed(BUTTON_STICK_RIGHT) - is_pressed(BUTTON_STICK_LEFT);
    }
    if (!is_pressed(BUTTON_A)) {
        return false;
    }
    sfx_play_sound(SOUND_MENU_NEXT);
    return true;
}

Ui::MenuScope Ui::menu(const char* fmt, ...) {
    DebugText label;
    va_list args;

    if (is_next_drawn()) {
        va_start(args, fmt);
        label = DebugText::format_args(fmt, args);
        va_end(args);
    }
    return add_menu({}, label);
}

Ui::MenuScope Ui::menu_with_id(const char* id, const char* name) {
    if (!is_next_drawn()) {
        return add_menu({}, {});
    }
    return add_menu(DebugText::format("%s", id), DebugText::format("%s", name));
}

/// `id` can be empty.
Ui::MenuScope Ui::add_menu(const DebugText& id, DebugText label) {
    bool isEntered = depth < openDepth && widgetCounts[depth] == menus[depth].cursor;
    u32 title = id.hash() * 31 + label.hash();
    s32 y = add_widget();

    if (isEntered) {
        depth++;
        widgetCounts[depth] = 0;
        if (depth == openDepth) {
            draw_with_id(id, label, (RIGHT_X - LEFT_X) * 2 / 3, TITLE_Y, MSG_PAL_YELLOW);
        }
        return { *this, true };
    }

    if (y >= 0) {
        draw_with_id(id, label, RIGHT_X - LEFT_X - ARROW_WIDTH, y, isFocused ? MSG_PAL_GREEN : MSG_PAL_WHITE);
        DebugText::format(">").draw(RIGHT_X - ARROW_WIDTH, y);
    }
    if (update_button()) {
        open_menu(title);
    } else if (isRestoring && depth == openDepth && nextDepth == openDepth && openDepth < restoredPlace.depth
               && title == restoredPlace.titles[openDepth])
    {
        menus[depth].cursor = widgetCounts[depth] - 1;
        open_menu(title);
        if (nextDepth == restoredPlace.depth) {
            menus[nextDepth].cursor = restoredPlace.cursor;
        }
    }
    return { *this, false };
}

void Ui::leave_menu() {
    depth--;
    isFocused = false;
}

void Ui::text(const char* fmt, ...) {
    va_list args;
    s32 y = add_widget(true);

    if (y >= 0) {
        va_start(args, fmt);
        DebugText::format_args(fmt, args).fit(RIGHT_X - LEFT_X).draw(LEFT_X, y);
        va_end(args);
    }
}

void Ui::separator() {
    s32 row = widgetCounts[depth] - menus[depth].scroll;

    if (depth == openDepth && !menus[depth].justOpened && row > 0 && row < VISIBLE_ROWS) {
        s32 y = row_y(row) - 2;
        startup_draw_prim_rect(LEFT_X, y, RIGHT_X, y + 1, 255, 255, 255, 96);
    }
}

bool Ui::button(const char* fmt, ...) {
    va_list args;
    s32 y = add_widget();

    if (y >= 0) {
        va_start(args, fmt);
        draw_option(DebugText::format_args(fmt, args), y);
        va_end(args);
    }
    return update_button();
}

bool Ui::number_s32(const char* label, s32& value, s32 min, s32 max, s32 step) {
    s32 y = add_widget();
    s32 previous = value;

    if (isFocused) {
        s32 direction = is_pressed(BUTTON_STICK_RIGHT) - is_pressed(BUTTON_STICK_LEFT);

        if (max - min > step * 10) {
            hint = MSG_DebugMenu_Number;
            if (heldButtons & BUTTON_R) {
                step *= 10;
            }
        }
        if (direction != 0) {
            value = CLAMP(value + direction * step, min, max);
        }
        if (value != previous) {
            sfx_play_sound(SOUND_MENU_CHANGE_SELECTION);
        }
    }
    draw_option(DebugText::format("%s", label), y);
    draw_value(DebugText::format("%ld", value), y);
    return value != previous;
}

bool Ui::cycle(const char* label, s32& index, s32 count, const char* name) {
    s32 y = add_widget();
    s32 step = 0;

    if (isFocused) {
        step = is_pressed(BUTTON_STICK_RIGHT | BUTTON_A) - is_pressed(BUTTON_STICK_LEFT);
    }
    draw_option(DebugText::format("%s", label), y);
    draw_value(DebugText::format("%s", name), y);
    if (step == 0 || count < 2) {
        return false;
    }
    index = (index + step + count) % count;
    sfx_play_sound(SOUND_MENU_CHANGE_SELECTION);
    return true;
}

bool Ui::hex(const char* label, u32& value, s32 digits) {
    s32 y = add_widget();
    u32 previous = value;

    if (isFocused) {
        if (is_pressed(BUTTON_A)) {
            editedDigit = editedDigit < 0 ? 0 : -1;
            sfx_play_sound(SOUND_MENU_NEXT);
        } else if (editedDigit >= 0) {
            s32 shift = (digits - 1 - editedDigit) * 4;
            u32 digit = (value >> shift) + is_pressed(BUTTON_STICK_UP) - is_pressed(BUTTON_STICK_DOWN);

            value = (value & ~(0xF << shift)) | ((digit & 0xF) << shift);
            editedDigit += is_pressed(BUTTON_STICK_RIGHT) - is_pressed(BUTTON_STICK_LEFT);
            editedDigit = CLAMP(editedDigit, 0, digits - 1);
        }
    }

    draw_option(DebugText::format("%s", label), y);
    if (y >= 0) {
        for (s32 i = 0; i < digits; i++) {
            s32 color = MSG_PAL_WHITE;

            if (isFocused) {
                color = i == editedDigit ? MSG_PAL_YELLOW : MSG_PAL_GREEN;
            }
            DebugText digit = DebugText::format("%lX", (value >> ((digits - 1 - i) * 4)) & 0xF);
            digit.draw(RIGHT_X - ARROW_WIDTH - (digits - i) * DIGIT_WIDTH, y, color);
        }
    }
    return value != previous;
}

const char* Ui::msg(s32 msgID) {
    msgText[0] = '\0';
    if (msgID != MSG_NONE && is_next_drawn()) {
        MSG_PTR data = (MSG_PTR) general_heap_malloc(MAX_MSG_SIZE);

        dma_load_msg(msgID, data);
        dx_msg_to_string(msgText, sizeof(msgText), data);
        general_heap_free(data);
    }
    return msgText;
}

void Ui::set_default_focus() {
    Menu& menu = menus[depth];

    if (depth == openDepth && menu.justOpened && !isRestoring) {
        menu.cursor = widgetCounts[depth] - 1;
        menu.hasDefaultFocus = true;
    }
}

bool Ui::z_button(s32 hintMsg) {
    if (!isFocused) {
        return false;
    }
    hint = hintMsg;
    return is_pressed(BUTTON_Z);
}

void Ui::back() {
    nextDepth = openDepth - 1;
}

void Ui::hide() {
    isVisible = false;
}

bool Ui::update(const char* title, u32 buttons, void (*contents)(Ui& ui)) {
    if (!isVisible) {
        isVisible = true;
        editedDigit = -1;
        // Ignore buttons that are already down.
        heldButtons = ~0;
        directionFrames = -0x7FFFFFFF;
        if (openDepth < 0) {
            openDepth = 0;
            init_menu(0, ROOT_KEY, 0);
        }
    }

    read_buttons(buttons);
    if (is_pressed(BUTTON_B)) {
        sfx_play_sound(SOUND_MENU_BACK);
        isRestoring = false;
        if (editedDigit >= 0) {
            editedDigit = -1;
        } else {
            close_menus(openDepth - 1);
            if (openDepth < 0) {
                isVisible = false;
                return false;
            }
        }
        // The widget count is for the menu that closed, so use no input this frame.
        newButtons = 0;
        pressedButtons = 0;
    }

    Menu& menu = menus[openDepth];

    nextDepth = openDepth;
    depth = 0;
    widgetCounts[0] = 0;
    widgetCounts[openDepth] = 0;
    pageDirection = 0;
    hint = MSG_NONE;
    if (editedDigit < 0) {
        move_cursor(menu);
    }

    draw_box(
        0, { .defaultStyleID = WINDOW_STYLE_20 }, PANEL_X, PANEL_Y, 0, PANEL_WIDTH, PANEL_HEIGHT, 224, 0, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, SCREEN_WIDTH, SCREEN_HEIGHT, nullptr
    );
    if (openDepth == 0) {
        DebugText::format("%s", title).draw(LEFT_X, TITLE_Y, MSG_PAL_YELLOW);
    }
    contents(*this);
    if (nextDepth == openDepth) {
        isRestoring = false;
    }

    finish_menu(menu);
    s32 right = RIGHT_X;
    if (menu.widgetCount > VISIBLE_ROWS) {
        s32 number = 0;
        s32 count = 0;
        for (s32 i = 0; i < menu.widgetCount; i++) {
            if (!isText[i]) {
                count++;
                number += i <= menu.cursor;
            }
        }
        DebugText position = DebugText::format("%ld / %ld", number, count);
        right -= position.width();
        position.draw(right, TITLE_Y);
        right -= HINT_SPACING;
    }
    if (hint != MSG_NONE) {
        draw_msg(hint, right - get_msg_width(hint, MSG_FONT_NORMAL), TITLE_Y, 255, MSG_PAL_WHITE, 0);
    }

    close_menus(nextDepth);
    openDepth = nextDepth;

    if (newButtons & INPUT_HIDE) {
        sfx_play_sound(SOUND_MENU_BACK);
        hide();
    }
    return isVisible;
}

#endif
