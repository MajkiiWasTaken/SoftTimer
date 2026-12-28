/**
 * @file linux.c
 * @brief Real-time software timer example for Linux.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <errno.h>

#include "softtimer.h"
#include "softtimer_manager.h"

#define TIMER_CAPACITY 4
#define EXAMPLE_DURATION_MS 10000

static softtimer_manager_t manager;

static softtimer_t timer_a;
static softtimer_t timer_b;

static softtimer_t *timer_storage[TIMER_CAPACITY];

/**
 * Timer callback context.
 */
typedef struct
{
    const char *name;
    uint32_t current_time;
} timer_context_t;

/**
 * @brief Check an operation result and report errors.
 *
 * @param operation Description of the performed operation.
 * @param result SoftTimer operation result code.
 *
 * @return true if the operation succeeded.
 * @return false otherwise.
 */
static bool check_result(
    const char *operation,
    softtimer_result_t result
)
{
    if (result == SOFTTIMER_OK)
    {
        return true;
    }

    fprintf(
        stderr,
        "[ERROR] %s: %s\n",
        operation,
        softtimer_result_to_string(result)
    );

    return false;
}

/**
 * @brief Retrieve the current monotonic timestamp.
 *
 * @param timestamp Pointer to the timestamp output in milliseconds.
 *
 * @return true if the timestamp was retrieved successfully.
 * @return false otherwise.
 */
static bool get_system_tick(uint32_t *timestamp)
{
    struct timespec time;

    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0)
    {
        return false;
    }

    /* Convert the monotonic timestamp to milliseconds. */
    uint64_t milliseconds =
        ((uint64_t)time.tv_sec * 1000ULL) +
        ((uint64_t)time.tv_nsec / 1000000ULL);

    /* Preserve the library's 32-bit timestamp format. */
    *timestamp = (uint32_t)milliseconds;

    return true;
}

/**
 * @brief Print timer expiration information.
 *
 * @param context Pointer to the timer callback context.
 */
static void timer_callback(void *context)
{
    const timer_context_t *data = context;

    printf(
        "[%6u ms] %s expired!\n",
        (unsigned)data->current_time,
        data->name
    );
}

int main(void)
{
    timer_context_t context_a = {
        .name = "Timer A",
        .current_time = 0
    };

    timer_context_t context_b = {
        .name = "Timer B",
        .current_time = 0
    };

    /* Initialize the software timer manager. */
    if (!check_result(
        "Initialize timer manager",
        softtimer_manager_init(
            &manager,
            timer_storage,
            TIMER_CAPACITY
        )
    ))
    {
        return 1;
    }

    /* Initialize both timer instances. */
    if (!check_result("Initialize Timer A", softtimer_init(&timer_a)) ||
        !check_result("Initialize Timer B", softtimer_init(&timer_b)))
    {
        return 1;
    }

    /* Register timer expiration callbacks. */
    if (!check_result(
        "Configure Timer A callback",
        softtimer_set_callback(
            &timer_a,
            timer_callback,
            &context_a
        )
    ))
    {
        return 1;
    }

    if (!check_result(
        "Configure Timer B callback",
        softtimer_set_callback(
            &timer_b,
            timer_callback,
            &context_b
        )
    ))
    {
        return 1;
    }

    /* Register both timers with the manager. */
    if (!check_result(
        "Register Timer A",
        softtimer_manager_add(&manager, &timer_a)
    ))
    {
        return 1;
    }

    if (!check_result(
        "Register Timer B",
        softtimer_manager_add(&manager, &timer_b)
    ))
    {
        return 1;
    }

    uint32_t start_time;

    if (!get_system_tick(&start_time))
    {
        perror("clock_gettime");

        return 1;
    }

    /* Start the periodic timer. */
    if (!check_result(
        "Start Timer A",
        softtimer_start(
            &timer_a,
            0,
            1000,
            SOFTTIMER_PERIODIC
        )
    ))
    {
        return 1;
    }

    /* Start the one-shot timer. */
    if (!check_result(
        "Start Timer B",
        softtimer_start(
            &timer_b,
            0,
            5000,
            SOFTTIMER_ONE_SHOT
        )
    ))
    {
        return 1;
    }

    printf("SoftTimer Linux example started.\n\n");

    while (true)
    {
        uint32_t current_time;

        if (!get_system_tick(&current_time))
        {
            perror("clock_gettime");

            return 1;
        }

        uint32_t elapsed = current_time - start_time;

        /* Update the timestamp available to each callback. */
        context_a.current_time = elapsed;
        context_b.current_time = elapsed;

        /* Process all registered software timers. */
        if (!check_result(
            "Process timer manager",
            softtimer_manager_process(&manager, elapsed)
        ))
        {
            return 1;
        }

        if (elapsed >= EXAMPLE_DURATION_MS)
        {
            break;
        }

        /*
         * Yield CPU time between iterations.
         *
         * This delay is part of the example application,
         * not the software timer library.
         */
        const struct timespec delay = {
            .tv_sec = 0,
            .tv_nsec = 1000000L
        };

        if (nanosleep(&delay, NULL) != 0 && errno != EINTR)
        {
            perror("nanosleep");

            return 1;
        }
    }

    printf("\nExample finished.\n");

    return 0;
}