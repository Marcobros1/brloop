# Especificación de estilo de botón: A (Ficha) — Q-162

**Fecha:** 2026-11-30
**Decisión:** Q-162 (estilo A "Ficha", por decisión del usuario; opción B del prototipo descartada)
**Alcance:** 17 controles `BS_OWNERDRAW` de `app/src/main.c` (`WM_DRAWITEM`): transporte (Anterior, Play, Siguiente, Velocidad), biblioteca (Abrir, Quitar, Vaciar, versión), modos (Biblioteca, Ajustes), idioma (EN, ES), tema (Sistema, Claro, Oscuro).
**Criterios de aceptación:** 1 a 5 (ver abajo).

## Resumen

Estilo A "Ficha": esquinas rectas, borde negro de 2 px sobre la superficie de la paleta, bisel inferior de 3 px (tono claro existente), hundimiento de 2 px de la cara al pulsar (cara desplazada 2 px a la derecha y abajo, ancho y alto reducidos 2 px cada uno, sin salir del rect del control; la zona clicable no cambia), y foco interior de 3 px (`DrawFocusRect`). Sin colores nuevos: todo se lee de la paleta existente (`UI_C_*` en `ui_types.h`, derivada de `palette.c`).

## Decisiones

- **Q-161:** Encogido de botones al 94 % al pulsar (fondo, borde e icono/texto). Zona clicable sin cambios. Sustituye al encogido solo del icono al 96 %.
- **Excepción de transporte y velocidad (decidida por el usuario):** los botones Anterior, Play, Siguiente y Velocidad miden 28 px de alto. Q-161 (94 %) deja solo 1 px de margen vertical; sumar el hundimiento de 2 px del estilo A hace que la cara se desborde del control. Por decisión del usuario, transporte y velocidad mantienen **solo el encogido 94 %** como efecto de pulsado y **no** el hundimiento 2 px. Los otros 13 botones sí aplican el hundimiento 2 px completo.
- **Q-163/Q-164:** Halo de Play eliminado (no funciona en Win32 con controles owner-draw).
- **Barrido de progreso:** retirado por decisión del usuario; no hay `progress_sweep` en el árbol.

## Dibujo por estado (sin test automático; revisar en brloop.exe)

| Estado | Borde | Cara | Texto | Foco |
|--------|-------|------|-------|------|
| Reposo | 2 px, `UI_C_BORDE` (= `UI_C_PRIMARIO`, texto del tema) | Superficie (`UI_C_SUPERFICIE`) | `pick_text_on(superficie)` (blanco o negro por contraste ≥4,5:1) | 3 px interior |
| Pulsado (13 botones) | 2 px | Hundida 2 px (cara desplazada 2 px, −2 px ancho/alto) | Igual que reposo | 3 px interior |
| Pulsado (transporte/velocidad) | 2 px | Encogida al 94 % (`shrink_rect`, `BUTTON_STYLE_PRESS_PERCENT`) | Igual que reposo | 3 px interior |
| Modo activo (Biblioteca/Ajustes) | 2 px | Acento (`UI_C_ACENTO`) | `pick_text_on(acento)` | 3 px interior |
| Deshabilitado | 2 px | Superficie | `COLOR_GRAYTEXT` (gris del sistema) | 3 px interior |

## Criterios de aceptación

1. **Borde negro de 2 px sobre la superficie** en todos los botones, en reposo y pulsado.
2. **Bisel inferior de 3 px** (tono claro existente, no color nuevo).
3. **Hundimiento de 2 px al pulsar** (cara desplazada, sin cambiar el rect del control ni la zona clicable), excepto transporte/velocidad (encogido 94 %).
4. **Contraste ≥ 4,5:1** del texto sobre superficie en ambos temas (Claro y Oscuro); verificado con `palette.c` y `ui_logic_tests.c` (`test_catalog_contrast`).
5. **Texto deshabilitado** en gris del sistema (`COLOR_GRAYTEXT`).

## Módulo puro probado

`app/src/button_style.c` + `app/include/button_style.h` (lógica pura, sin ventana ni HDC):
- `button_style_face_rect`: rect de la cara en reposo y pulsado, clampeado al control.
- `button_style_face_fill`: acento si el modo está activo, superficie si no.
- `button_style_text_fg`: gris del sistema si está deshabilitado; blanco/negro por mejor contraste si no.

Pruebas en `app/tests/ui_logic_tests.c`: `test_button_style_face_rect_rest`, `test_button_style_face_rect_pressed`, `test_button_style_face_rect_pressed_small_control`, `test_button_style_face_fill`, `test_button_style_text_fg`. Resultado: 184 checks, 0 fallos.

## Build

Compilar con `powershell -ExecutionPolicy Bypass -File app\build.ps1`. Salida 0, 0 warnings con `/W4 /WX`. `$testLink` incluye `user32.lib` porque `button_style.c` (en `srcCommon`, compartido por `ui_logic_tests.exe`) llama a `GetSysColor` para el texto deshabilitado; sin él el enlace de `ui_logic_tests.exe` falla con LNK2019.

## No implementado (decidido explícitamente)

- Barrido de progreso (retirado por el usuario).
- Halo de Play (Q-163/Q-164).
