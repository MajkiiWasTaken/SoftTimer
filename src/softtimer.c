/**
 * @file softtimer.c
 * @brief Implementation of the software timer library.
 * 
 * Made by: Michal Švrček
 */

#include "softtimer.h"

#include <stddef.h>

void softtimer_init(softtimer_t *timer)
{
    if (timer == NULL)
    {
        return;
    }

    /* Initialize the timer to its default inactive state. */
    timer->start_time = 0;
    timer->interval = 0;
    timer->mode = SOFTTIMER_ONE_SHOT;
    timer->running = false;
}

void softtimer_start(
    softtimer_t *timer,
    uint32_t current_time,
    uint32_t interval,
    softtimer_mode_t mode
)
{
    /* Reject invalid timer instances and zero-length intervals. */
    if (timer == NULL || interval == 0)
    {
        return;
    }

    /* Ensure that the requested operating mode is supported. */
    if (mode != SOFTTIMER_ONE_SHOT &&
        mode != SOFTTIMER_PERIODIC)
    {
        return;
    }

    /* Configure and activate the timer. */
    timer->start_time = current_time;
    timer->interval = interval;
    timer->mode = mode;
    timer->running = true;
}

void softtimer_stop(softtimer_t *timer)
{
    if (timer == NULL)
    {
        return;
    }

    /* Preserve the configuration while deactivating the timer. */
    timer->running = false;
}

bool softtimer_expired(
    softtimer_t *timer,
    uint32_t current_time
)
{
    /* Ignore invalid or inactive timer instances. */
    if (timer == NULL || !timer->running)
    {
        return false;
    }

    /*
     * Unsigned subtraction handles timestamp wraparound
     * within a single counter cycle.
     */
    uint32_t elapsed = current_time - timer->start_time;

    /* The configured interval has not elapsed yet. */
    if (elapsed < timer->interval)
    {
        return false;
    }

    if (timer->mode == SOFTTIMER_PERIODIC)
    {
        /*
         * Advance the start timestamp by the number of
         * completed periods instead of using current_time.
         *
         * This preserves the original timing schedule and
         * prevents cumulative drift caused by delayed polling.
         */
        uint32_t periods = elapsed / timer->interval;

        timer->start_time += periods * timer->interval;
    }
    else
    {
        /* One-shot timers stop after their first expiration. */
        timer->running = false;
    }

    return true;
}

bool softtimer_is_running(const softtimer_t *timer)
{
    if (timer == NULL)
    {
        return false;
    }

    return timer->running;
}