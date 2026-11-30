#ifndef BUTTON_STYLE_H
#define BUTTON_STYLE_H

#include <windows.h>

/* Estilo A "ficha" (Q-162): esquinas rectas, borde de 2 px, bisel inferior de
 * 3 px y hundimiento de 2 px al pulsar. La zona clicable nunca cambia. */
#define BUTTON_STYLE_BEVEL_REST   3   /* grosor del borde inferior en reposo */
#define BUTTON_STYLE_BEVEL_PRESSED 1  /* grosor del borde inferior pulsado */
#define BUTTON_STYLE_SINK         2   /* hundimiento en px al pulsar */
#define BUTTON_STYLE_PRESS_PERCENT 94 /* encogido Q-161 (transporte/velocidad) */

/* Rect de la cara interna del botón dentro del rect del control.
 * En reposo la cara ocupa todo el rect del control. Al pulsar se hunde
 * BUTTON_STYLE_SINK px: se desplaza SINK px a derecha y abajo y se reduce
 * ancho y alto en SINK cada uno, sin salir del rect del control (la zona
 * clicable no cambia). Si el control es demasiado pequeño, la cara se clampea
 * al rect del control. */
RECT button_style_face_rect(const RECT *control, int pressed);

/* Color de relleno de la cara para un botón de modo/estado:
 * activo -> acento, inactivo -> superficie. */
COLORREF button_style_face_fill(int active, COLORREF surface, COLORREF accent);

/* Color del texto del botón.
 * Deshabilitado -> gris del sistema (COLOR_GRAYTEXT).
 * Habilitado -> blanco o negro, el de mayor contraste contra `bg`. */
COLORREF button_style_text_fg(int disabled, COLORREF bg);

#endif /* BUTTON_STYLE_H */
