/**
 * @file test_softtimer.c
 * @brief Unit tests for the software timer library.
 */

/* Keep assertions enabled in all test build configurations. */
#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "softtimer.h"
#include "softtimer_manager.h"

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

    softtimer_start(&timer, 100, 1000, SOFTTIMER_ONE_SHOT);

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

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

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

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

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
    softtimer_start(&timer, UINT32_MAX - 499, 1000, SOFTTIMER_ONE_SHOT);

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

    softtimer_start(&timer, 0, 1000, SOFTTIMER_PERIODIC);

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

    softtimer_set_callback(&timer, test_callback_handler, &counter);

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

    softtimer_set_callback(&timer, test_callback_handler, &counter);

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

    assert(softtimer_pause(&timer, 600) == SOFTTIMER_OK);
    assert(softtimer_is_paused(&timer));
    assert(!softtimer_is_running(&timer));

    /* A paused timer must not expire. */
    assert(!softtimer_expired(&timer, 1000));

    assert(softtimer_resume(&timer, 1100) == SOFTTIMER_OK);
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

    assert(softtimer_restart(&timer, 500) == SOFTTIMER_OK);

    assert(!softtimer_expired(&timer, 1000));
    assert(!softtimer_expired(&timer, 1499));
    assert(softtimer_expired(&timer, 1500));

    /* Verify that an expired timer can be restarted. */
    assert(softtimer_restart(&timer, 2000) == SOFTTIMER_OK);
    assert(softtimer_expired(&timer, 3000));
}

/**
 * @brief Verify rejection of invalid timer state transitions.
 */
static void test_invalid_transitions(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_pause(&timer, 0) == SOFTTIMER_ERROR_INVALID_STATE);

    assert(softtimer_resume(&timer, 0) == SOFTTIMER_ERROR_INVALID_STATE);

    assert(softtimer_restart(&timer, 0) == SOFTTIMER_ERROR_NOT_CONFIGURED);

    assert(softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_OK);

    assert(softtimer_resume(&timer, 100) == SOFTTIMER_ERROR_INVALID_STATE);

    assert(softtimer_pause(&timer, 200) == SOFTTIMER_OK);

    assert(softtimer_pause(&timer, 300) == SOFTTIMER_ERROR_INVALID_STATE);

    assert(softtimer_stop(&timer) == SOFTTIMER_OK);

    assert(!softtimer_is_paused(&timer));

    assert(softtimer_resume(&timer, 400) == SOFTTIMER_ERROR_INVALID_STATE);

    /* Verify protection of pending expiration events. */
    assert(softtimer_start(&timer, 500, 100, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_OK);

    assert(softtimer_pause(&timer, 600) == SOFTTIMER_ERROR_PENDING_EXPIRATION);

    assert(softtimer_expired(&timer, 600));
}

/**
 * @brief Verify pause and resume across timestamp wraparound.
 */
static void test_pause_overflow(void)
{
    softtimer_t timer;

    softtimer_init(&timer);

    softtimer_start(&timer, UINT32_MAX - 499, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_pause(&timer, UINT32_MAX - 99) == SOFTTIMER_OK);
    assert(softtimer_resume(&timer, 100) == SOFTTIMER_OK);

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

    assert(softtimer_pause(&timer, 400) == SOFTTIMER_OK);
    assert(softtimer_resume(&timer, 1000) == SOFTTIMER_OK);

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

    assert(softtimer_pause(&timer, 500) == SOFTTIMER_OK);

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

    assert(softtimer_pause(&timer, 400) == SOFTTIMER_OK);

    assert(softtimer_get_remaining(&timer, 500, &remaining));
    assert(remaining == 600);

    assert(softtimer_get_remaining(&timer, 2000, &remaining));
    assert(remaining == 600);

    assert(softtimer_resume(&timer, 2000) == SOFTTIMER_OK);

    assert(softtimer_get_remaining(&timer, 2300, &remaining));
    assert(remaining == 300);
}

/**
 * @brief Verify manager initialization.
 */
static void test_manager_init(void)
{
    softtimer_manager_t manager;
    softtimer_t *storage[4];

    assert(softtimer_manager_init(&manager, storage, 4) == SOFTTIMER_OK);
    assert(softtimer_manager_get_count(&manager) == 0);
    assert(manager.capacity == 4);
    assert(!manager.processing);
}

/**
 * @brief Verify timer registration and capacity limits.
 */
static void test_manager_add(void)
{
    softtimer_manager_t manager;
    softtimer_t *storage[2];

    softtimer_t timer_a;
    softtimer_t timer_b;
    softtimer_t timer_c;

    assert(softtimer_manager_init(&manager, storage, 2) == SOFTTIMER_OK);

    softtimer_init(&timer_a);
    softtimer_init(&timer_b);
    softtimer_init(&timer_c);

    assert(softtimer_manager_add(&manager, &timer_a) == SOFTTIMER_OK);

    /* Duplicate registration must be rejected. */
    assert(softtimer_manager_add(&manager, &timer_a) ==
           SOFTTIMER_ERROR_ALREADY_REGISTERED);

    assert(softtimer_manager_add(&manager, &timer_b) == SOFTTIMER_OK);
    assert(softtimer_manager_get_count(&manager) == 2);

    /* Registration beyond capacity must be rejected. */
    assert(softtimer_manager_add(&manager, &timer_c) ==
           SOFTTIMER_ERROR_CAPACITY_EXCEEDED);
}

/**
 * @brief Verify timer removal and storage compaction.
 */
static void test_manager_remove(void)
{
    softtimer_manager_t manager;
    softtimer_t *storage[3];

    softtimer_t timer_a;
    softtimer_t timer_b;
    softtimer_t timer_c;

    assert(softtimer_manager_init(&manager, storage, 3) == SOFTTIMER_OK);

    softtimer_init(&timer_a);
    softtimer_init(&timer_b);
    softtimer_init(&timer_c);

    assert(softtimer_manager_add(&manager, &timer_a) == SOFTTIMER_OK);
    assert(softtimer_manager_add(&manager, &timer_b) == SOFTTIMER_OK);
    assert(softtimer_manager_add(&manager, &timer_c) == SOFTTIMER_OK);

    assert(softtimer_manager_remove(&manager, &timer_b) == SOFTTIMER_OK);
    assert(softtimer_manager_get_count(&manager) == 2);

    assert(manager.timers[0] == &timer_a);
    assert(manager.timers[1] == &timer_c);

    assert(softtimer_manager_remove(&manager, &timer_b) ==
           SOFTTIMER_ERROR_NOT_FOUND);
}

/**
 * @brief Verify independent callback execution through the manager.
 */
static void test_manager_process(void)
{
    softtimer_manager_t manager;
    softtimer_t *storage[2];

    softtimer_t timer_a;
    softtimer_t timer_b;

    uint32_t counter_a = 0;
    uint32_t counter_b = 0;

    assert(softtimer_manager_init(&manager, storage, 2) == SOFTTIMER_OK);

    softtimer_init(&timer_a);
    softtimer_init(&timer_b);

    softtimer_set_callback(&timer_a, test_callback_handler, &counter_a);

    softtimer_set_callback(&timer_b, test_callback_handler, &counter_b);

    assert(softtimer_manager_add(&manager, &timer_a) == SOFTTIMER_OK);
    assert(softtimer_manager_add(&manager, &timer_b) == SOFTTIMER_OK);

    softtimer_start(&timer_a, 0, 500, SOFTTIMER_PERIODIC);
    softtimer_start(&timer_b, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_manager_process(&manager, 500) == SOFTTIMER_OK);

    assert(counter_a == 1);
    assert(counter_b == 0);

    assert(softtimer_manager_process(&manager, 1000) == SOFTTIMER_OK);

    assert(counter_a == 2);
    assert(counter_b == 1);

    assert(softtimer_manager_process(&manager, 1500) == SOFTTIMER_OK);

    assert(counter_a == 3);
    assert(counter_b == 1);
}

/**
 * @brief Attempt recursive manager processing.
 */
static void recursive_manager_callback(void *context)
{
    softtimer_manager_t *manager = context;

    assert(softtimer_manager_process(manager, 1000) == SOFTTIMER_ERROR_BUSY);

    assert(softtimer_manager_add(manager, manager->timers[0]) ==
           SOFTTIMER_ERROR_BUSY);

    assert(softtimer_manager_remove(manager, manager->timers[0]) ==
           SOFTTIMER_ERROR_BUSY);
}

/**
 * @brief Verify protection against recursive manager processing.
 */
static void test_manager_recursion(void)
{
    softtimer_manager_t manager;
    softtimer_t timer;
    softtimer_t *storage[1];

    assert(softtimer_manager_init(&manager, storage, 1) == SOFTTIMER_OK);

    softtimer_init(&timer);

    softtimer_set_callback(&timer, recursive_manager_callback, &manager);

    assert(softtimer_manager_add(&manager, &timer) == SOFTTIMER_OK);

    softtimer_start(&timer, 0, 1000, SOFTTIMER_ONE_SHOT);

    assert(softtimer_manager_process(&manager, 1000) == SOFTTIMER_OK);
    assert(!manager.processing);
    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify rejection of null pointer arguments.
 */
static void test_null_pointer(void)
{
    assert(softtimer_init(NULL) == SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_start(NULL, 0, 1000, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_stop(NULL) == SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_set_callback(NULL, NULL, NULL) ==
           SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_process(NULL, 0) == SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_pause(NULL, 0) == SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_resume(NULL, 0) == SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_restart(NULL, 0) == SOFTTIMER_ERROR_NULL_POINTER);
}

/**
 * @brief Verify rejection of zero-length timer intervals.
 */
static void test_invalid_interval(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_start(&timer, 0, 0, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_ERROR_INVALID_INTERVAL);

    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify rejection of unsupported timer modes.
 */
static void test_invalid_mode(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_start(&timer, 0, 1000, (softtimer_mode_t)99) ==
           SOFTTIMER_ERROR_INVALID_MODE);

    assert(!softtimer_is_running(&timer));
}

/**
 * @brief Verify that invalid operations preserve timer configuration.
 */
static void test_configuration_preserved(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_start(&timer, 100, 1000, SOFTTIMER_PERIODIC) ==
           SOFTTIMER_OK);

    /* Attempt to replace the configuration with invalid values. */
    assert(softtimer_start(&timer, 500, 0, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_ERROR_INVALID_INTERVAL);

    /* Verify that the original configuration remains unchanged. */
    assert(timer.start_time == 100);
    assert(timer.interval == 1000);
    assert(timer.mode == SOFTTIMER_PERIODIC);
    assert(softtimer_is_running(&timer));
}

/**
 * @brief Verify manager initialization error handling.
 */
static void test_manager_errors(void)
{
    softtimer_manager_t manager = {0};
    softtimer_t timer;
    softtimer_t *storage[2];

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_manager_init(NULL, storage, 2) ==
           SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_manager_init(&manager, NULL, 2) ==
           SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_manager_init(&manager, storage, 0) ==
           SOFTTIMER_ERROR_INVALID_CAPACITY);

    assert(softtimer_manager_add(&manager, &timer) ==
           SOFTTIMER_ERROR_INVALID_STATE);

    assert(softtimer_manager_init(&manager, storage, 2) == SOFTTIMER_OK);

    assert(softtimer_manager_add(&manager, NULL) ==
           SOFTTIMER_ERROR_NULL_POINTER);

    assert(softtimer_manager_remove(&manager, &timer) ==
           SOFTTIMER_ERROR_NOT_FOUND);
}

/**
 * @brief Verify human-readable operation result descriptions.
 */
static void test_result_to_string(void)
{
    assert(strcmp(softtimer_result_to_string(SOFTTIMER_OK), "Success") == 0);

    assert(strcmp(softtimer_result_to_string(SOFTTIMER_ERROR_BUSY),
                  "Manager busy") == 0);

    assert(strcmp(softtimer_result_to_string((softtimer_result_t)999),
                  "Unknown error") == 0);
}

/**
 * @brief Verify periodic timing across timestamp wraparound.
 */
static void test_periodic_overflow(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(
        softtimer_start(&timer, UINT32_MAX - 499, 1000, SOFTTIMER_PERIODIC) ==
        SOFTTIMER_OK);

    assert(!softtimer_expired(&timer, 499));
    assert(softtimer_expired(&timer, 500));

    assert(!softtimer_expired(&timer, 1499));
    assert(softtimer_expired(&timer, 1500));
}

/**
 * @brief Verify the maximum supported timer interval.
 */
static void test_max_interval(void)
{
    softtimer_t timer;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_start(&timer, 0, UINT32_MAX, SOFTTIMER_ONE_SHOT) ==
           SOFTTIMER_OK);

    assert(!softtimer_expired(&timer, UINT32_MAX - 1));
    assert(softtimer_expired(&timer, UINT32_MAX));
}

/**
 * @brief Verify disabling a registered callback.
 */
static void test_callback_disable(void)
{
    softtimer_t timer;
    uint32_t counter = 0;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(softtimer_set_callback(&timer, test_callback_handler, &counter) ==
           SOFTTIMER_OK);

    assert(softtimer_start(&timer, 0, 1000, SOFTTIMER_PERIODIC) ==
           SOFTTIMER_OK);

    assert(softtimer_process(&timer, 1000) == SOFTTIMER_OK);
    assert(counter == 1);

    assert(softtimer_set_callback(&timer, NULL, NULL) == SOFTTIMER_OK);

    assert(softtimer_process(&timer, 2000) == SOFTTIMER_OK);
    assert(counter == 1);
    assert(softtimer_is_running(&timer));
}

/**
 * @brief Verify invalid remaining time queries.
 */
static void test_remaining_invalid(void)
{
    softtimer_t timer;
    uint32_t remaining = 123;

    assert(softtimer_init(&timer) == SOFTTIMER_OK);

    assert(!softtimer_get_remaining(NULL, 0, &remaining));
    assert(remaining == 123);

    assert(!softtimer_get_remaining(&timer, 0, &remaining));
    assert(remaining == 123);

    assert(!softtimer_get_remaining(&timer, 0, NULL));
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
    test_manager_init();
    test_manager_add();
    test_manager_remove();
    test_manager_process();
    test_manager_recursion();
    test_null_pointer();
    test_invalid_interval();
    test_invalid_mode();
    test_configuration_preserved();
    test_manager_errors();
    test_result_to_string();
    test_periodic_overflow();
    test_max_interval();
    test_callback_disable();
    test_remaining_invalid();

    printf("All SoftTimer tests passed.\n");

    return 0;
}