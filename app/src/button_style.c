/* button_style.c: pure UI logic for owner-draw buttons (style A, ficha, Q-162).
 *
 * These functions have no window, no GDI device context and no palette
 * dependency: they take values and return values. That makes them testable
 * headless through ui_logic_tests.c. The actual drawing (2 px border, 3 px
 * lower bevel, 2 px sink, 3 px inner focus rect) stays in main.c's WM_DRAWITEM
 * because it needs an HDC. No colours are invented: everything is read from
 * the existing palette (UI_C_* in ui_types.h).
 */
#include "button_style.h"

#include <math.h>

/* Luminancia relativa sRGB (misma operación que pick_text_on en main.c). */
static double srgb_luminance(int c)
{
    double v = c / 255.0;
    return v <= 0.03928 ? v / 12.92 : pow((v + 0.055) / 1.055, 2.4);
}

RECT button_style_face_rect(const RECT *control, int pressed)
{
    RECT face = *control;
    if (pressed) {
        face.left += BUTTON_STYLE_SINK;
        face.top += BUTTON_STYLE_SINK;
        face.right -= BUTTON_STYLE_SINK;
        face.bottom -= BUTTON_STYLE_SINK;
        /* Clamp: la cara nunca sale del rect del control. */
        if (face.left < control->left)
            face.left = control->left;
        if (face.top < control->top)
            face.top = control->top;
        if (face.right > control->right)
            face.right = control->right;
        if (face.bottom > control->bottom)
            face.bottom = control->bottom;
        /* Si el control es demasiado pequeño para el hundimiento, la cara
         * se queda en el rect del control (no se hunde). */
        if (face.right - face.left <= 0 || face.bottom - face.top <= 0)
            return *control;
    }
    return face;
}

COLORREF button_style_face_fill(int active, COLORREF surface, COLORREF accent)
{
    return active ? accent : surface;
}

COLORREF button_style_text_fg(int disabled, COLORREF bg)
{
    if (disabled)
        return GetSysColor(COLOR_GRAYTEXT);
    double lr = srgb_luminance(GetRValue(bg));
    double lg = srgb_luminance(GetGValue(bg));
    double lb = srgb_luminance(GetBValue(bg));
    double lum = 0.2126 * lr + 0.7152 * lg + 0.0722 * lb;
    double vs_white = 1.05 / (lum + 0.05);
    double vs_black = (lum + 0.05) / 0.05;
    return vs_white >= vs_black ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x00, 0x00, 0x00);
}
