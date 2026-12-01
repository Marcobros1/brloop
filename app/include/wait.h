#ifndef WAIT_H
#define WAIT_H

#include <windows.h>

#include "player.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Processes the Win32 messages for `ms` ms (instead of sleeping) so the UI
 * under test keeps receiving callbacks while it waits.
 * Depends on neither audio nor a real window: only on the message queue. */
void wait_pump(DWORD ms);

/* Waits until `cond` returns true or `timeout_ms` expires.
 * Returns the final value of `cond`: 1 if it was met, 0 on timeout
 * (a failure, never a hang). This is the function exercised with mocks. */
int wait_until_pred(int (*cond)(void), DWORD timeout_ms);

/* Sets the player that wait_until_for_test reads the playback state from.
 * Lets a test player (or NULL) be injected without depending on the
 * selftest. */
void wait_set_player(Player *player);

/* Waits until the player reaches the state `want` or the timeout expires.
 * Returns 1 if it reached it, 0 if not. */
int wait_until_for_test(PlayerState want, DWORD timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* WAIT_H */
