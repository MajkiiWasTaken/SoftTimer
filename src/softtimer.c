/**
 * @file softtimer.c
 * @brief Implementation of the software timer library.
 *
 * Made by: Michal Švrček
 */

#include "softtimer.h"

#include <stddef.h>
#include <stdio.h>

softtimer_result_t softtimer_init(softtimer_t *timer)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    /* Initialize the timer to its default inactive state. */
    timer->start_time = 0;
    timer->interval = 0;
    timer->paused_elapsed = 0;
    timer->mode = SOFTTIMER_ONE_SHOT;
    timer->callback = NULL;
    timer->context = NULL;
    timer->running = false;
    timer->paused = false;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_start(softtimer_t *timer,
                                   uint32_t current_time,
                                   uint32_t interval,
                                   softtimer_mode_t mode)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (interval == 0)
    {
        return SOFTTIMER_ERROR_INVALID_INTERVAL;
    }

    if (mode != SOFTTIMER_ONE_SHOT && mode != SOFTTIMER_PERIODIC)
    {
        return SOFTTIMER_ERROR_INVALID_MODE;
    }

    /*
     * Modify the timer configuration only after all
     * input parameters have been validated.
     */
    timer->start_time = current_time;
    timer->interval = interval;
    timer->mode = mode;
    timer->paused_elapsed = 0;
    timer->paused = false;
    timer->running = true;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_stop(softtimer_t *timer)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    /* Deactivate the timer and discard its paused state. */
    timer->running = false;
    timer->paused = false;
    timer->paused_elapsed = 0;

    return SOFTTIMER_OK;
}

bool softtimer_expired(softtimer_t *timer, uint32_t current_time)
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

softtimer_result_t softtimer_set_callback(softtimer_t *timer,
                                          softtimer_callback_t callback,
                                          void *context)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    /* Store the callback and its user-defined context. */
    timer->callback = callback;
    timer->context = context;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_process(softtimer_t *timer, uint32_t current_time)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (softtimer_expired(timer, current_time))
    {
        /* Execute the registered callback if available. */
        if (timer->callback != NULL)
        {
            timer->callback(timer->context);
        }
    }

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_pause(softtimer_t *timer, uint32_t current_time)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (!timer->running)
    {
        return SOFTTIMER_ERROR_INVALID_STATE;
    }

    uint32_t elapsed = current_time - timer->start_time;

    /* Prevent pending expiration events from being hidden. */
    if (elapsed >= timer->interval)
    {
        return SOFTTIMER_ERROR_PENDING_EXPIRATION;
    }

    /* Preserve elapsed time before suspending execution. */
    timer->paused_elapsed = elapsed;
    timer->running = false;
    timer->paused = true;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_resume(softtimer_t *timer, uint32_t current_time)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (!timer->paused)
    {
        return SOFTTIMER_ERROR_INVALID_STATE;
    }

    /*
     * Reconstruct the start timestamp to preserve
     * the previously elapsed time.
     */
    timer->start_time = current_time - timer->paused_elapsed;

    timer->paused_elapsed = 0;
    timer->paused = false;
    timer->running = true;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_restart(softtimer_t *timer, uint32_t current_time)
{
    if (timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (timer->interval == 0)
    {
        return SOFTTIMER_ERROR_NOT_CONFIGURED;
    }

    /* Restart the timer while preserving its configuration. */
    timer->start_time = current_time;
    timer->paused_elapsed = 0;
    timer->paused = false;
    timer->running = true;

    return SOFTTIMER_OK;
}

bool softtimer_is_paused(const softtimer_t *timer)
{
    if (timer == NULL)
    {
        return false;
    }

    return timer->paused;
}

softtimer_state_t softtimer_get_state(const softtimer_t *timer)
{
    if (timer == NULL)
    {
        return SOFTTIMER_STATE_INVALID;
    }

    if (timer->paused)
    {
        return SOFTTIMER_STATE_PAUSED;
    }

    if (timer->running)
    {
        return SOFTTIMER_STATE_RUNNING;
    }

    return SOFTTIMER_STATE_STOPPED;
}

bool softtimer_get_remaining(const softtimer_t *timer,
                             uint32_t current_time,
                             uint32_t *remaining)
{
    if (timer == NULL || remaining == NULL)
    {
        return false;
    }

    uint32_t elapsed;

    if (timer->paused)
    {
        /* Use the elapsed time recorded before pausing. */
        elapsed = timer->paused_elapsed;
    }
    else if (timer->running)
    {
        /* Calculate elapsed time with wraparound support. */
        elapsed = current_time - timer->start_time;
    }
    else
    {
        return false;
    }

    /*
     * Clamp the remaining time to zero when expiration
     * is pending to prevent unsigned subtraction underflow.
     */
    if (elapsed >= timer->interval)
    {
        *remaining = 0;
    }
    else
    {
        *remaining = timer->interval - elapsed;
    }

    return true;
}

const char *softtimer_result_to_string(softtimer_result_t result)
{
    switch (result)
    {
    case SOFTTIMER_OK:
        return "Success";

    case SOFTTIMER_ERROR_NULL_POINTER:
        return "Null pointer";

    case SOFTTIMER_ERROR_INVALID_INTERVAL:
        return "Invalid timer interval";

    case SOFTTIMER_ERROR_INVALID_MODE:
        return "Invalid timer mode";

    case SOFTTIMER_ERROR_INVALID_STATE:
        return "Invalid state";

    case SOFTTIMER_ERROR_NOT_CONFIGURED:
        return "Timer not configured";

    case SOFTTIMER_ERROR_PENDING_EXPIRATION:
        return "Pending timer expiration";

    case SOFTTIMER_ERROR_INVALID_CAPACITY:
        return "Invalid manager capacity";

    case SOFTTIMER_ERROR_CAPACITY_EXCEEDED:
        return "Manager capacity exceeded";

    case SOFTTIMER_ERROR_ALREADY_REGISTERED:
        return "Timer already registered";

    case SOFTTIMER_ERROR_NOT_FOUND:
        return "Timer not found";

    case SOFTTIMER_ERROR_BUSY:
        return "Manager busy";

    default:
        return "Unknown error";
    }
}