/**
 * @file softtimer_manager.h
 * @brief Management of multiple software timer instances.
 *
 * Made by: Michal Švrček
 */

#ifndef SOFTTIMER_MANAGER_H
#define SOFTTIMER_MANAGER_H

#include <stddef.h>
#include <stdbool.h>

#include "softtimer.h"

/**
 * Software timer manager instance.
 */
typedef struct
{
    softtimer_t **timers; /**< Array of registered timer pointers. */
    size_t capacity;      /**< Maximum number of registered timers. */
    size_t count;         /**< Current number of registered timers. */
    bool processing;      /**< Manager processing state. */
} softtimer_manager_t;

/**
 * @brief Initialize a software timer manager.
 *
 * The storage array is provided by the caller and must remain
 * valid for the lifetime of the manager.
 *
 * @param manager Pointer to the manager instance.
 * @param storage Array used to store registered timer pointers.
 * @param capacity Number of elements in the storage array.
 *
 * @return true if initialization succeeded.
 * @return false if the arguments are invalid.
 */
bool softtimer_manager_init(
    softtimer_manager_t *manager,
    softtimer_t **storage,
    size_t capacity
);

/**
 * @brief Register a software timer.
 *
 * Duplicate registrations and registrations during manager
 * processing are rejected.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param timer Pointer to the initialized timer instance.
 *
 * @return true if the timer was registered.
 * @return false if registration failed.
 */
bool softtimer_manager_add(
    softtimer_manager_t *manager,
    softtimer_t *timer
);

/**
 * @brief Remove a registered software timer.
 *
 * Removing a timer does not stop or modify the timer itself.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param timer Pointer to the timer instance.
 *
 * @return true if the timer was removed.
 * @return false if removal failed.
 */
bool softtimer_manager_remove(
    softtimer_manager_t *manager,
    softtimer_t *timer
);

/**
 * @brief Process all registered software timers.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @return true if processing succeeded.
 * @return false if the manager is invalid or already processing.
 *
 * @note Callbacks must not reinitialize or modify the manager's
 *       timer registry during processing.
 */
bool softtimer_manager_process(
    softtimer_manager_t *manager,
    uint32_t current_time
);

/**
 * @brief Get the number of registered software timers.
 *
 * @param manager Pointer to the initialized manager instance.
 *
 * @return Number of registered timers, or zero if invalid.
 */
size_t softtimer_manager_get_count(
    const softtimer_manager_t *manager
);

#endif /* SOFTTIMER_MANAGER_H */