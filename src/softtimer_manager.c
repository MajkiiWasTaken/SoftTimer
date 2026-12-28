/**
 * @file softtimer_manager.c
 * @brief Implementation of the software timer manager.
 *
 * Made by: Michal Švrček
 */

#include "softtimer_manager.h"

bool softtimer_manager_init(softtimer_manager_t *manager, softtimer_t **storage, size_t capacity)
{
    if (manager == NULL || storage == NULL || capacity == 0)
    {
        return false;
    }

    /* Initialize the manager using caller-provided storage. */
    manager->timers = storage;
    manager->capacity = capacity;
    manager->count = 0;
    manager->processing = false;

    return true;
}

bool softtimer_manager_add(softtimer_manager_t *manager, softtimer_t *timer)
{
    if (manager == NULL || timer == NULL)
    {
        return false;
    }

    if (manager->processing || manager->count >= manager->capacity)
    {
        return false;
    }

    /* Prevent duplicate timer registrations. */
    for (size_t i = 0; i < manager->count; i++)
    {
        if (manager->timers[i] == timer)
        {
            return false;
        }
    }

    manager->timers[manager->count] = timer;
    manager->count++;

    return true;
}

bool softtimer_manager_remove(softtimer_manager_t *manager, softtimer_t *timer)
{
    if (manager == NULL || timer == NULL)
    {
        return false;
    }

    if (manager->processing)
    {
        return false;
    }

    for (size_t i = 0; i < manager->count; i++)
    {
        if (manager->timers[i] == timer)
        {
            /*
             * Shift subsequent entries to preserve
             * the original registration order.
             */
            for (size_t j = i; j + 1 < manager->count; j++)
            {
                manager->timers[j] = manager->timers[j + 1];
            }

            manager->count--;
            manager->timers[manager->count] = NULL;

            return true;
        }
    }

    return false;
}

bool softtimer_manager_process(softtimer_manager_t *manager, uint32_t current_time)
{
    if (manager == NULL || manager->processing)
    {
        return false;
    }

    /*
     * Prevent recursive processing and registry
     * modifications from within callbacks.
     */
    manager->processing = true;

    for (size_t i = 0; i < manager->count; i++)
    {
        softtimer_process(
            manager->timers[i],
            current_time
        );
    }

    manager->processing = false;

    return true;
}

size_t softtimer_manager_get_count(const softtimer_manager_t *manager)
{
    if (manager == NULL)
    {
        return 0;
    }

    return manager->count;
}