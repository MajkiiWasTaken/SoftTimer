/**
 * @file main.c
 * @brief Demonstration of the software timer manager.
 */

#include <stdio.h>

#include "softtimer.h"
#include "softtimer_manager.h"

#define TIMER_CAPACITY 4

static softtimer_manager_t manager;

static softtimer_t timer_a;
static softtimer_t timer_b;

static softtimer_t *timer_storage[TIMER_CAPACITY];

/**
 * @brief Print the name of an expired timer.
 *
 * @param context Pointer to the timer name.
 */
static void timer_callback(void *context)
{
    const char *name = context;

    printf("%s expired!\n", name);
}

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

int main(void)
{
    static char name_a[] = "Timer A";
    static char name_b[] = "Timer B";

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
        softtimer_set_callback(&timer_a, timer_callback, name_a)
    ))
    {
        return 1;
    }

    if (!check_result(
        "Configure Timer B callback",
        softtimer_set_callback(&timer_b, timer_callback, name_b)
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

    /* Configure a periodic 500 ms timer. */
    if (!check_result(
        "Start Timer A",
        softtimer_start(
            &timer_a,
            0,
            500,
            SOFTTIMER_PERIODIC
        )
    ))
    {
        return 1;
    }

    /* Configure a one-shot 2000 ms timer. */
    if (!check_result(
        "Start Timer B",
        softtimer_start(
            &timer_b,
            0,
            2000,
            SOFTTIMER_ONE_SHOT
        )
    ))
    {
        return 1;
    }

    printf(
        "Registered timers: %zu\n",
        softtimer_manager_get_count(&manager)
    );

    /* Simulate a system clock advancing in 100 ms steps. */
    for (uint32_t now = 0; now <= 3000; now += 100)
    {
        printf("Time: %u ms\n", (unsigned)now);

        if (!check_result(
            "Process timer manager",
            softtimer_manager_process(&manager, now)
        ))
        {
            return 1;
        }
    }

    return 0;
}