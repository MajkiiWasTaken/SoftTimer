/**
 * @file main.c
 * @brief Basic SoftTimer usage example.
 *
 * Demonstrates a non-blocking one-shot timer using a
 * simulated millisecond system clock.
 */

#include <stdio.h>

#include "softtimer.h"

int main(void)
{
    softtimer_t timer;

    /* Initialize the software timer instance. */
    softtimer_init(&timer);

    /* Start a one-shot timer with a 1000 ms interval. */
    softtimer_start(
        &timer,
        0,
        1000,
        SOFTTIMER_ONE_SHOT
    );

    /*
     * Simulate a system clock advancing in 100 ms steps.
     *
     * On an embedded target, the current timestamp would
     * typically be provided by a hardware timer or SysTick.
     */
    for (uint32_t now = 0; now <= 2000; now += 100)
    {
        printf("Current time: %u ms\n", (unsigned)now);

        if (softtimer_expired(&timer, now))
        {
            printf("Timer expired!\n");
        }
    }

    return 0;
}