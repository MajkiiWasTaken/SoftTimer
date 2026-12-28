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

    printf("All SoftTimer tests passed.\n");

    return 0;
}