/**
 * @file softtimer_manager.c
 * @brief Implementation of the software timer manager.
 *
 * Made by: Michal Švrček
 */

#include "softtimer_manager.h"

/**
 * @brief Validate the internal manager configuration.
 *
 * @param manager Pointer to the manager instance.
 *
 * @return true if the manager configuration is valid.
 */
static bool manager_is_valid(const softtimer_manager_t *manager)
{
    return manager != NULL && manager->timers != NULL &&
           manager->capacity > 0 && manager->count <= manager->capacity;
}

softtimer_result_t softtimer_manager_init(softtimer_manager_t *manager,
                                          softtimer_t **storage,
                                          size_t capacity)
{
    if (manager == NULL || storage == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (capacity == 0)
    {
        return SOFTTIMER_ERROR_INVALID_CAPACITY;
    }

    /* Initialize the manager using caller-provided storage. */
    manager->timers = storage;
    manager->capacity = capacity;
    manager->count = 0;
    manager->processing = false;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_manager_add(softtimer_manager_t *manager,
                                         softtimer_t *timer)
{
    if (manager == NULL || timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (!manager_is_valid(manager))
    {
        return SOFTTIMER_ERROR_INVALID_STATE;
    }

    if (manager->processing)
    {
        return SOFTTIMER_ERROR_BUSY;
    }

    /* Prevent duplicate timer registrations. */
    for (size_t i = 0; i < manager->count; i++)
    {
        if (manager->timers[i] == timer)
        {
            return SOFTTIMER_ERROR_ALREADY_REGISTERED;
        }
    }

    if (manager->count >= manager->capacity)
    {
        return SOFTTIMER_ERROR_CAPACITY_EXCEEDED;
    }

    manager->timers[manager->count] = timer;
    manager->count++;

    return SOFTTIMER_OK;
}

softtimer_result_t softtimer_manager_remove(softtimer_manager_t *manager,
                                            softtimer_t *timer)
{
    if (manager == NULL || timer == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (!manager_is_valid(manager))
    {
        return SOFTTIMER_ERROR_INVALID_STATE;
    }

    if (manager->processing)
    {
        return SOFTTIMER_ERROR_BUSY;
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

            return SOFTTIMER_OK;
        }
    }

    return SOFTTIMER_ERROR_NOT_FOUND;
}

softtimer_result_t softtimer_manager_process(softtimer_manager_t *manager,
                                             uint32_t current_time)
{
    if (manager == NULL)
    {
        return SOFTTIMER_ERROR_NULL_POINTER;
    }

    if (!manager_is_valid(manager))
    {
        return SOFTTIMER_ERROR_INVALID_STATE;
    }

    if (manager->processing)
    {
        return SOFTTIMER_ERROR_BUSY;
    }

    /* Prevent recursive manager processing. */
    manager->processing = true;

    for (size_t i = 0; i < manager->count; i++)
    {
        softtimer_result_t result =
            softtimer_process(manager->timers[i], current_time);

        if (result != SOFTTIMER_OK)
        {
            /* Release the processing state before returning. */
            manager->processing = false;

            return result;
        }
    }

    manager->processing = false;

    return SOFTTIMER_OK;
}

size_t softtimer_manager_get_count(const softtimer_manager_t *manager)
{
    if (!manager_is_valid(manager))
    {
        return 0;
    }

    return manager->count;
}
