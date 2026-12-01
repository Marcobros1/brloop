#ifndef PANEL_SLIDE_H
#define PANEL_SLIDE_H

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Pure panel slide math. No HWND, no timer.
 * progress: 0.0..1.0 (clamps if outside).
 * width: panel width in pixels.
 * direction: -1 = old panel leaves to the left, new enters from the right
 *            (Library -> Settings). +1 = old panel leaves to the right,
 *            new enters from the left (Settings -> Library).
 * Returns offset relative to layout's normal X.
 *   Old panel: 0 -> direction * width.
 *   New panel: -direction * width -> 0. */
int panel_slide_old_offset(double progress, int width, int direction);
int panel_slide_new_offset(double progress, int width, int direction);

/* Union of the two positions a control occupies between two consecutive
 * frames of the slide: `rc` offset by `off_prev` (where it was) and by
 * `off_curr` (where it is). It serves to invalidate only the control's
 * trail as it moves, without touching the rest of the window. No HWND, no
 * timer. */
RECT panel_slide_frame_rect(const RECT *rc, int off_prev, int off_curr);

#ifdef __cplusplus
}
#endif

#endif /* PANEL_SLIDE_H */