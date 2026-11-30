/* Automated unit tests for the wait helpers (wait.c): console, no window,
 * no audio. wait_until_pred() is driven with a mocked condition so each case
 * runs in milliseconds and never depends on a real timer or device.
 *
   Usage: wait_tests.exe
 */
#include <windows.h>

#include <stdio.h>
#include <stdlib.h>

#include "player.h"
#include "wait.h"

static int g_pass, g_fail;

/* ----------------------------------------------------------------- waits --- */

/* Mock condition: returns 1 from the call `g_true_from` onwards. */
static int g_calls;
static int g_true_from;

static int mock_cond(void)
{
    g_calls++;
    return g_calls >= g_true_from;
}

static void check(int ok, const char *fmt, ...)
{
    va_list ap;
    char msg[1024], line[1100];
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    snprintf(line, sizeof line, "[%s] %s", ok ? "PASS" : "FAIL", msg);
    puts(line);
    fflush(stdout);
    if (ok)
        g_pass++;
    else
        g_fail++;
}

static void test_cond_true_immediately(void)
{
    g_calls = 0;
    g_true_from = 1;
    check(wait_until_pred(mock_cond, 100) == 1, "cond already true: returns 1");
    check(g_calls == 1, "cond already true: a single call (%d)", g_calls);
}

static void test_cond_true_after_several_polls(void)
{
    g_calls = 0;
    g_true_from = 3;
    check(wait_until_pred(mock_cond, 100) == 1, "cond after several polls: returns 1");
    check(g_calls >= 3, "cond after several polls: enough calls (>=3, was %d)", g_calls);
}

static void test_cond_timeout_returns_zero(void)
{
    g_calls = 0;
    g_true_from = 100000; /* never met within the given time */
    check(wait_until_pred(mock_cond, 30) == 0, "cond never met: returns 0 (timeout)");
    check(g_calls > 1, "cond never met: made several polls (%d)", g_calls);
}

static void test_wait_pump_headless(void)
{
    /* No window and no own message queue: it must not block nor fail. */
    wait_pump(5);
    check(1, "wait_pump without a window returns without blocking");
}

/* ------------------------------------------------------------ player path --- */

static void test_wait_until_for_test_stopped(void)
{
    Player *p = player_create(0); /* headless, no audio */
    check(p != NULL, "headless player is created");
    if (p) {
        wait_set_player(p);
        /* The initial state is STOPPED and wait_until_for_test sees it
         * without waiting. */
        check(wait_until_for_test(PLAYER_STOPPED, 50) == 1,
              "initial STOPPED state is met immediately");
        check(wait_until_for_test(PLAYER_PLAYING, 5) == 0,
              "PLAYING state is not met without playing (timeout)");
        player_destroy(p);
    }
}

int main(void)
{
    puts("=== T2 wait unit tests (headless, no audio and no window) ===");
    fflush(stdout);

    test_cond_true_immediately();
    test_cond_true_after_several_polls();
    test_cond_timeout_returns_zero();
    test_wait_pump_headless();
    test_wait_until_for_test_stopped();

    {
        char line[200];
        snprintf(line, sizeof line, "RESULT: %s (%d checks, %d failed)",
                 g_fail ? "FAIL" : "PASS", g_pass + g_fail, g_fail);
        puts(line);
        fflush(stdout);
    }
    return g_fail ? 1 : 0;
}
