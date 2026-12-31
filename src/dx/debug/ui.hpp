#pragma once

#include "common.h"
#include "dx/debug/save.h"

#include <span>

class DebugText;

/// Immediate-mode menus. Menus and the cursor are remembered by position, so add the same widgets every frame.
class Ui {
public:
    class [[nodiscard]] MenuScope {
    public:
        MenuScope(Ui& ui, bool entered)
            : ui(ui)
            , entered(entered) {
        }
        MenuScope(const MenuScope&) = delete;
        MenuScope& operator=(const MenuScope&) = delete;
        ~MenuScope() {
            if (entered) {
                ui.leave_menu();
            }
        }

        explicit operator bool() const {
            return entered;
        }

    private:
        Ui& ui;
        bool entered;
    };

    /// Runs one frame, showing the menu if it's hidden. Returns false when it hides.
    bool update(const char* title, u32 buttons, void (*contents)(Ui& ui));

    /// Which menu is open, for restore().
    DebugMenuPlace place() const;

    /// Reopens the menus at `place`, as far as they still exist, on the next update.
    void restore(const DebugMenuPlace& place);

    /// if (auto menu = ui.menu("Stats")) { ... }
    [[gnu::format(printf, 2, 3)]] MenuScope menu(const char* fmt, ...);

    /// A menu labeled with an ID, in another color, and its name.
    MenuScope menu_with_id(const char* id, const char* name);

    [[gnu::format(printf, 2, 3)]] void text(const char* fmt, ...);

    /// Draws a line above the next widget.
    void separator();

    /// Returns true when pressed.
    [[gnu::format(printf, 2, 3)]] bool button(const char* fmt, ...);

    // The rest return true when the value changes.

    template <typename T> bool toggle(const char* label, T& value) {
        static constexpr const char* NAMES[] = { "Off", "On" };
        return choice(label, value, NAMES);
    }

    template <typename T> bool number(const char* label, T& value, s32 min, s32 max, s32 step = 1) {
        s32 wide = value;
        bool changed = number_s32(label, wide, min, max, step);
        if (changed) {
            value = wide;
        }
        return changed;
    }

    /// `names[0]` is the name of the value `first`.
    template <typename T> bool choice(const char* label, T& value, std::span<const char* const> names, s32 first = 0) {
        s32 index = value - first;
        s32 count = names.size();
        bool changed = cycle(label, index, count, index >= 0 && index < count ? names[index] : "?");
        if (changed) {
            value = index + first;
        }
        return changed;
    }

    /// Steps through `count` options, showing `name` as the current one.
    bool cycle(const char* label, s32& index, s32 count, const char* name);

    bool hex(const char* label, u32& value, s32 digits);

    /// The text of a message, for the next widget's label. Valid until the next call.
    const char* msg(s32 msgID);

    /// Whether the next widget's label can be seen. Check this before doing slow work to make one.
    bool is_next_drawn() const;

    /// Starts the cursor on the last widget.
    void set_default_focus();

    /// Gives the last widget a Z action, described by the message `hintMsg`.
    bool z_button(s32 hintMsg);

    /// Closes the current submenu.
    void back();

    /// Hides the menu until the next update, which reopens it at the same place.
    void hide();

private:
    static constexpr s32 MAX_DEPTH = DEBUG_MENU_MAX_DEPTH;
    static constexpr s32 MAX_WIDGETS = 512;
    static constexpr s32 MAX_REMEMBERED = 32;

    struct Menu {
        u32 key;
        u32 title;
        s32 cursor;
        s32 scroll;
        s32 widgetCount;
        bool justOpened;
        bool hasDefaultFocus;
    };

    struct RememberedMenu {
        u32 key;
        s32 cursor;
        s32 scroll;
    };

    MenuScope add_menu(const DebugText& id, DebugText label);
    void leave_menu();
    bool number_s32(const char* label, s32& value, s32 min, s32 max, s32 step);

    void init_menu(s32 index, u32 key, u32 title);
    void open_menu(u32 title);
    void remember_menu(const Menu& menu);
    void close_menus(s32 newDepth);
    void move_cursor(Menu& menu);
    void finish_menu(Menu& menu);

    void read_buttons(u32 buttons);
    bool is_pressed(u32 buttons) const;

    s32 add_widget(bool text = false);
    bool update_button();

    void draw_option(DebugText label, s32 y) const;
    void draw_value(DebugText value, s32 y) const;

    Menu menus[MAX_DEPTH] = {};
    s32 openDepth = -1;
    s32 nextDepth = -1;
    // Closed menus, most recent first.
    RememberedMenu remembered[MAX_REMEMBERED] = {};
    DebugMenuPlace restoredPlace = {};

    u32 heldButtons = 0;
    u32 newButtons = 0;
    // New buttons, plus directions that repeat while held.
    u32 pressedButtons = 0;
    s32 directionFrames = 0;

    // The menu that widgets are being added to.
    s32 depth = 0;
    s32 widgetCounts[MAX_DEPTH] = {};

    bool isVisible = false;
    bool isRestoring = false;
    // Which widgets in the open menu are text.
    bool isText[MAX_WIDGETS] = {};

    // About the last widget.
    bool isFocused = false;

    // About the focused widget.
    s32 pageDirection = 0;
    s32 hint = 0;
    s32 editedDigit = -1;

    char msgText[64] = {};
};
