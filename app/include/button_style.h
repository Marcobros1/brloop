#ifndef BUTTON_STYLE_H
#define BUTTON_STYLE_H

#include <windows.h>

/* Style A "card" (Q-162): square corners, 2 px border, 3 px lower bevel and
 * 2 px sink when pressed. The clickable area never changes. */
#define BUTTON_STYLE_BEVEL_REST   3   /* bottom border thickness at rest */
#define BUTTON_STYLE_BEVEL_PRESSED 1  /* bottom border thickness when pressed */
#define BUTTON_STYLE_SINK         2   /* sink in px when pressed */
#define BUTTON_STYLE_PRESS_PERCENT 94 /* Q-161 shrink (transport/speed) */

/* Rect of the button's inner face inside the control rect.
 * At rest the face covers the whole control rect. When pressed it sinks
 * BUTTON_STYLE_SINK px: it moves SINK px right and down and shrinks by
 * SINK px in width and height, without leaving the control rect (the
 * clickable area does not change). If the control is too small, the face is
 * clamped to the control rect. */
RECT button_style_face_rect(const RECT *control, int pressed);

/* Fill colour of the face for a mode/state button:
 * active -> accent, inactive -> surface. */
COLORREF button_style_face_fill(int active, COLORREF surface, COLORREF accent);

/* Text colour of the button.
 * Disabled -> system grey (COLOR_GRAYTEXT).
 * Enabled -> white or black, whichever has the higher contrast against `bg`. */
COLORREF button_style_text_fg(int disabled, COLORREF bg);

#endif /* BUTTON_STYLE_H */
