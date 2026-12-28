/**
 * @file test_softtimer.c
 * @brief Unit tests for the software timer library.
 */

#include <assert.h>
#include <stdio.h>

#include "softtimer.h"

/**
 * @brief Verify the default state of an initialized timer.
 */
static void test_init(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    assert(timer.start_time == 0);
    assert(timer.interval == 0);
    assert(timer.mode == SOFTTIMER_ONE_SHOT);
    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify timer configuration and activation.
 */
static void test_start(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(
        &timer,
        100,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    assert(timer.start_time == 100);
    assert(timer.interval == 1000);
    assert(softtimer_is_running(&timer));
}

/**
 * @brief Verify that a running timer can be stopped.
 */
static void test_stop(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(
        &timer,
        0,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    softtimer_stop(&timer);

    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify one-shot expiration at the interval boundary.
 */
static void test_expiration(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(
        &timer,
        0,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    assert(!softtimer_expired(&timer, 999));
    assert(softtimer_expired(&timer, 1000));

    /* A one-shot timer must not expire again. */
    assert(!softtimer_expired(&timer, 1001));
}

/**
 * @brief Verify timer operation across timestamp wraparound.
 */
static void test_overflow(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    /* Start the timer shortly before the counter wraps. */
    softtimer_start(
        &timer,
        UINT32_MAX - 499,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    assert(!softtimer_expired(&timer, 499));
    assert(softtimer_expired(&timer, 500));
}

/**
 * @brief Verify repeated expiration of a periodic timer.
 */
static void test_periodic(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(
        &timer,
        0,
        1000,
        SOFTTIMER_PERIODIC
    );

    assert(!softtimer_expired(&timer, 999));
    assert(softtimer_expired(&timer, 1000));
    assert(softtimer_is_running(&timer));

    assert(!softtimer_expired(&timer, 1999));
    assert(softtimer_expired(&timer, 2000));
    assert(softtimer_expired(&timer, 3000));
}

/**
 * @brief Increment the callback invocation counter.
 *
 * @param context Pointer to the invocation counter.
 */
static void test_callback_handler(void *context)
{
    uint32_t *counter = context;

    (*counter)++;
}

/**
 * @brief Verify repeated callback execution.
 */
static void test_periodic_callback(void)
{
    softtimer_t timer;
    uint32_t counter = 0;

    softtimer_init(&timer);

    softtimer_set_callback(
        &timer,
        test_callback_handler,
        &counter
    );

    softtimer_start(&timer, 0, 1000, SOFTTIMER_PERIODIC);

    softtimer_process(&timer, 999);
    assert(counter == 0);

    softtimer_process(&timer, 1000);
    assert(counter == 1);

    softtimer_process(&timer, 1001);
    assert(counter == 1);

    softtimer_process(&timer, 2000);
    assert(counter == 2);
}

/**
 * @brief Verify that a one-shot callback executes only once.
 */
static void test_one_shot_callback(void)
{
    softtimer_t timer;
    uint32_t counter = 0;

    softtimer_init(&timer);

    softtimer_set_callback(
        &timer,
        test_callback_handler,
        &counter
    );

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    softtimer_process(&timer, 1000);
    softtimer_process(&timer, 2000);
    softtimer_process(&timer, 3000);

    assert(counter == 1);
    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify timer processing without a registered callback.
 */
static void test_no_callback(void)
{
    softtimer_t timer;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    softtimer_process(&timer, 1000);

    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify that delayed polling does not cause timer drift.
 */
static void test_periodic_drift(void)
{
    softtimer_t timer;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_PERIODIC);

    assert(softtimer_expired(&timer, 1100));
    assert(!softtimer_expired(&timer, 1999));
    assert(softtimer_expired(&timer, 2000));

    /* Verify that missed periods are consolidated. */
    assert(softtimer_expired(&timer, 5500));
    assert(!softtimer_expired(&timer, 5500));
    assert(!softtimer_expired(&timer, 5999));
    assert(softtimer_expired(&timer, 6000));
}

/**
 * @brief Verify elapsed time preservation across pause and resume.
 */
static void test_pause_resume(void)
{
    softtimer_t timer;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_pause(&timer, 600));
    assert(softtimer_is_paused(&timer));
    assert(!softtimer_is_running(&timer));

    /* A paused timer must not expire. */
    assert(!softtimer_expired(&timer, 1000));

    assert(softtimer_resume(&timer, 1100));
    assert(!softtimer_is_paused(&timer));
    assert(softtimer_is_running(&timer));

    /* Only 400 ticks remain after resuming. */
    assert(!softtimer_expired(&timer, 1499));
    assert(softtimer_expired(&timer, 1500));
}

/**
 * @brief Verify restarting a previously configured timer.
 */
static void test_restart(void)
{
    softtimer_t timer;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_restart(&timer, 500));

    assert(!softtimer_expired(&timer, 1000));
    assert(!softtimer_expired(&timer, 1499));
    assert(softtimer_expired(&timer, 1500));

    /* Verify that an expired timer can be restarted. */
    assert(softtimer_restart(&timer, 2000));
    assert(softtimer_expired(&timer, 3000));
}

/**
 * @brief Verify rejection of invalid timer state transitions.
 */
static void test_invalid_transitions(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    assert(!softtimer_pause(&timer, 0));
    assert(!softtimer_resume(&timer, 0));
    assert(!softtimer_restart(&timer, 0));

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(!softtimer_resume(&timer, 100));
    assert(softtimer_pause(&timer, 200));
    assert(!softtimer_pause(&timer, 300));

    softtimer_stop(&timer);

    assert(!softtimer_is_paused(&timer));
    assert(!softtimer_resume(&timer, 400));

    /* A pending expiration must not be hidden by pausing. */
    softtimer_start(&timer, 500, 100, SOFTTIMER_ONE_SHOT);

    assert(!softtimer_pause(&timer, 600));
    assert(softtimer_expired(&timer, 600));
}

/**
 * @brief Verify pause and resume across timestamp wraparound.
 */
static void test_pause_overflow(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(
        &timer,
        UINT32_MAX - 499,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    assert(softtimer_pause(&timer, UINT32_MAX - 99));
    assert(softtimer_resume(&timer, 100));

    assert(!softtimer_expired(&timer, 699));
    assert(softtimer_expired(&timer, 700));
}

/**
 * @brief Verify periodic timing after resuming a paused timer.
 */
static void test_periodic_resume(void)
{
    softtimer_t timer;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_PERIODIC);

    assert(softtimer_pause(&timer, 400));
    assert(softtimer_resume(&timer, 1000));

    assert(!softtimer_expired(&timer, 1599));
    assert(softtimer_expired(&timer, 1600));

    assert(!softtimer_expired(&timer, 2599));
    assert(softtimer_expired(&timer, 2600));
}

/**
 * @brief Verify timer state reporting.
 */
static void test_get_state(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    assert(softtimer_get_state(&timer) == SOFTTIMER_STATE_STOPPED);

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_get_state(&timer) == SOFTTIMER_STATE_RUNNING);

    softtimer_pause(&timer, 500);

    assert(softtimer_get_state(&timer) == SOFTTIMER_STATE_PAUSED);

    softtimer_stop(&timer);

    assert(softtimer_get_state(&timer) == SOFTTIMER_STATE_STOPPED);
    assert(softtimer_get_state(NULL) == SOFTTIMER_STATE_INVALID);
}

/**
 * @brief Verify remaining time calculation.
 */
static void test_get_remaining(void)
{
    softtimer_t timer;
    uint32_t remaining;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_get_remaining(&timer, 0, &remaining));
    assert(remaining == 1000);

    assert(softtimer_get_remaining(&timer, 400, &remaining));
    assert(remaining == 600);

    assert(softtimer_get_remaining(&timer, 1000, &remaining));
    assert(remaining == 0);

    assert(softtimer_get_remaining(&timer, 1200, &remaining));
    assert(remaining == 0);

    /* Reading remaining time must not consume expiration. */
    assert(softtimer_expired(&timer, 1200));

    assert(!softtimer_get_remaining(&timer, 1200, &remaining));
}

/**
 * @brief Verify remaining time while a timer is paused.
 */
static void test_paused_remaining(void)
{
    softtimer_t timer;
    uint32_t remaining;

    softtimer_init(&timer);
    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_pause(&timer, 400));

    assert(softtimer_get_remaining(&timer, 500, &remaining));
    assert(remaining == 600);

    assert(softtimer_get_remaining(&timer, 2000, &remaining));
    assert(remaining == 600);

    assert(softtimer_resume(&timer, 2000));

    assert(softtimer_get_remaining(&timer, 2300, &remaining));
    assert(remaining == 300);
}

/**
 * @brief Execute all software timer unit tests.
 *
 * @return Zero if all tests pass.
 */
int main(void)
{
    test_init();
    test_start();
    test_stop();
    test_expiration();
    test_overflow();
    test_periodic();
    test_periodic_callback();
    test_one_shot_callback();
    test_no_callback();
    test_periodic_drift();
    test_pause_resume();
    test_restart();
    test_invalid_transitions();
    test_pause_overflow();
    test_periodic_resume();
    test_get_state();
    test_get_remaining();
    test_paused_remaining();

    printf("All SoftTimer tests passed.\n");

    return 0;
}