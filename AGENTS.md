# BRLoop: instrucciones para agentes

Reproductor de ficheros `.brstm` para Windows, en C con la API Win32. `app/` es la aplicación, `core/` el decodificador y sus herramientas de consola. El diseño del código está en `ARCHITECTURE.md` y la dirección visual en `DESIGN.md`.

**Este repositorio es público.** Escribe rutas relativas al repo y deja fuera datos personales, credenciales y rutas de un ordenador concreto, también en commits y PR.

## Compilar

- App y tests: `powershell -ExecutionPolicy Bypass -File app\build.ps1`
- Herramientas de `core/`: `powershell -ExecutionPolicy Bypass -File core\build.ps1`
- Usa siempre PowerShell, sin `cmd`, `cmd /c` ni ficheros `.bat`.
- No hay gestor de paquetes: un worktree nuevo compila sin instalar nada. Hacen falta Visual Studio 2022 con las herramientas de C++ (`Microsoft.VisualStudio.Component.VC.Tools.x86.x64`) y el Windows SDK. Si el build se para con `vswhere.exe not found; Visual Studio 2022 with C++ tools is required` o un error parecido, avisa en vez de instalarlo tú.
- Un `.c` nuevo de la app se añade a `app/sources.txt`. Si usa ventanas o GDI, añádelo también a `$windowUi` en `app/build.ps1`, para que no entre en los tests sin ventana.

## Pruebas

- Lógica: `app\build\ui_logic_tests.exe`, sin ventana ni audio. Termina con `RESULT: PASS` y código 0. Los tests nuevos van en `app/tests/ui_logic_tests.c`.
- Ventana: `app\build\brloop.exe --selftest <ficheros>`. Antes de lanzarlo, define `MKW_SETTINGS_DIR` con una carpeta temporal, para no tocar los ajustes reales de `%APPDATA%`, y `MKW_SILENT_AUDIO=1`, para que no suene.
- La verificación completa necesita una colección propia de `.brstm` y vgmstream: `tests/README.md`.
- El aspecto visual no tiene test automático. Describe el cambio y pide que se revise en `app\build\brloop.exe`; solo esa revisión lo da por bueno.

## Cómo se trabaja

1. **Spec primero.** Lee la de la funcionalidad en `docs/specs/` y cita en la entrega el criterio que cumples. Si no hay spec, pregunta antes de programar.
2. **Decisiones.** Las referencias `Q-nnn` son decisiones del registro `.orca/preguntas.md`, que es local y no llega a los worktrees. Una decisión manda sobre la spec: si se contradicen o necesitas leer una, pregunta.
3. **TDD en la lógica.** Escribe el test, comprueba que falla y después haz el código (skill `tdd`).
4. **Entrega.** Di qué test falló primero y qué pasó después. El build tiene que salir limpio con `/W4 /WX` y los tests en verde.

## CI

- `ci.yml`: `whitespace-check`, `build-core`, `build-app`, `coverage-selftest`, `coverage-logic`, `coverage-core`, `sonar` y `cleanup`.
- `coverage-selftest` en verde no demuestra que el selftest pase: el runner no tiene audio y sus fallos solo dan un aviso. Lee el log o ejecútalo en local.
- `player_tests.exe` se compila en el CI, pero no se ejecuta.
- OpenCppCoverage 0.9.9.0 lo instala el CI; en local no hace falta.
- `secretos.yml` busca credenciales con gitleaks en los commits de la PR.
- `pr-validation.yml` exige:
  - Título `tipo(alcance): descripción`, con el alcance obligatorio. Ejemplo: `fix(ui): corrige el foco`.
  - Rama `tipo/nombre`, con los mismos tipos que el título.
  - Descripción de 10 caracteres o más, y ningún binario.

## Ficheros

- Texto en LF y sin espacios al final de las líneas: `whitespace-check` rechaza las líneas nuevas que no cumplan.
- Nunca se suben `.brstm`, audio de terceros, ejecutables ni ficheros llamados `nul`. En Bash, redirige a `/dev/null`: `2>nul` crea un fichero que Windows apenas deja borrar.
