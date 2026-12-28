/**
 * @file main.c
 * @brief Demonstration of software timer callbacks.
 */

#include <stdio.h>

#include "softtimer.h"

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

int main(void)
{
    softtimer_t timer_a;
    softtimer_t timer_b;

    char name_a[] = "Timer A";
    char name_b[] = "Timer B";

    softtimer_init(&timer_a);
    softtimer_init(&timer_b);

    /* Register callbacks for both timer instances. */
    softtimer_set_callback(&timer_a, timer_callback, name_a);
    softtimer_set_callback(&timer_b, timer_callback, name_b);

    /* Configure a periodic 500 ms timer. */
    softtimer_start(
        &timer_a,
        0,
        500,
        SOFTTIMER_PERIODIC
    );

    /* Configure a one-shot 2000 ms timer. */
    softtimer_start(
        &timer_b,
        0,
        2000,
        SOFTTIMER_ONE_SHOT
    );

    /* Simulate a system clock advancing in 100 ms steps. */
    for (uint32_t now = 0; now <= 3000; now += 100)
    {
        printf("Time: %u ms\n", (unsigned)now);

        softtimer_process(&timer_a, now);
        softtimer_process(&timer_b, now);
    }

    return 0;
}