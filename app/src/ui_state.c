#include "ui_state.h"
#include "strings.h"

#include <windows.h>
#include <commctrl.h>

/* Win32 pattern: one instance of the whole UI lives in file-scope globals
 * (single window, single player). Everything below is UI-thread-only, so no
 * lock is needed here - the only cross-thread object is g_player, which has
 * its own critical section. */
Controls g_controls;
HWND g_hwnd;
Player *g_player;
HFONT g_font;
int g_font_loaded;
HBRUSH g_brushFace;
HBRUSH g_brushBg;
HBRUSH g_brushBorder;
ThemeChoice g_theme_choice = THEME_SYSTEM;
int g_ui_theme_dark;
int g_active_mode;
LibraryState g_library = { NULL, 0, 0, -1 };
PlayerSnapshot g_player_snapshot;
uint32_t g_last_reported_error;
int g_decode_reported;
int g_selftest_mode;
FILE *g_selftest_report;
wchar_t g_selftest_invalid_path[1024];
int g_has_invalid_path;
wchar_t g_nameFull[512];
uint64_t g_progress_position;
uint64_t g_progress_total;
uint32_t g_progress_loop_start;
int g_progress_has_loop;
int g_progress_dragging;
int g_progress_drag_x;
HBRUSH g_brushProgFill;   /* played portion */
HBRUSH g_brushProgLoop;   /* loop region */
HBRUSH g_brushProgMarker; /* loop start line */
SettingsStatus g_settings_status = SETTINGS_OK;

void move_ctl(HWND h, int x, int y, int w, int hh)
{
    if (h)
        SetWindowPos(h, NULL, x, y, w, hh,
                     SWP_NOZORDER | SWP_NOACTIVATE);
}

void set_status(const wchar_t *text)
{
    if (g_controls.status)
        SendMessageW(g_controls.status, SB_SETTEXTW, 0, (LPARAM)text);
}

/* Last status message key and argument, so the bar can be re-translated
 * when the language changes. STR_KEY_COUNT means "no message stored". */
StrKey g_last_status_key = STR_KEY_COUNT;
static wchar_t g_last_status_arg[256] = L"";

/* Formats a stored status message for the current language. Keys that take
 * an argument use %s; keys without an argument ignore `arg`. */
static const wchar_t *format_status_text(StrKey key, const wchar_t *arg)
{
    static wchar_t out[512];
    const wchar_t *fmt = tr(key);
    if (arg && arg[0] && wcscmp(fmt, L"%s") != 0 && wcsstr(fmt, L"%s") != NULL) {
        swprintf(out, 512, fmt, arg);
        return out;
    }
    return fmt;
}

void set_status_key(StrKey key, const wchar_t *arg)
{
    g_last_status_key = key;
    if (arg) {
        size_t n = sizeof g_last_status_arg / sizeof *g_last_status_arg;
        wcscpy_s(g_last_status_arg, n, arg);
    } else {
        g_last_status_arg[0] = L'\0';
    }
    set_status(format_status_text(key, g_last_status_arg));
}

/* Re-translates the last stored status message for the current language and
 * redraws the bar. Called from set_language() so a message shown before a
 * language switch follows the new language at once. */
void refresh_status_text(void)
{
    if (g_last_status_key != STR_KEY_COUNT)
        set_status_key(g_last_status_key, g_last_status_arg);
}

/* Same storage for the short system message next to the state text. */
StrKey g_last_system_key = STR_KEY_COUNT;
static wchar_t g_last_system_arg[256] = L"";

void set_system_message_key(StrKey key, const wchar_t *arg)
{
    g_last_system_key = key;
    if (arg) {
        size_t n = sizeof g_last_system_arg / sizeof *g_last_system_arg;
        wcscpy_s(g_last_system_arg, n, arg);
    } else {
        g_last_system_arg[0] = L'\0';
    }
    set_system_message(format_status_text(key, g_last_system_arg));
}

void refresh_system_message(void)
{
    if (g_last_system_key != STR_KEY_COUNT)
        set_system_message_key(g_last_system_key, g_last_system_arg);
}

void ctl_show(HWND h, int show)
{
    if (h)
        ShowWindow(h, show ? SW_SHOW : SW_HIDE);
}

/* Apply a speed button: send it to the engine and update the label at once. */
void apply_speed(uint32_t ppm)
{
    wchar_t buf[40];
    player_set_speed(g_player, ppm);
    format_speed(buf, 40, ppm);
    SetWindowTextW(g_controls.valSpeed, buf);
}
