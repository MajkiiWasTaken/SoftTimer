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
 * @retval SOFTTIMER_OK Initialization succeeded.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Invalid pointer argument.
 * @retval SOFTTIMER_ERROR_INVALID_CAPACITY Capacity is zero.
 *
 * @note Must not be called while the manager is processing.
 */
softtimer_result_t softtimer_manager_init(softtimer_manager_t *manager,
                                          softtimer_t **storage,
                                          size_t capacity);

/**
 * @brief Register a software timer.
 *
 * Duplicate registrations and registrations during manager
 * processing are rejected.
 *
 * @note Registered timers must remain valid until removed.
 * @note A timer must not be registered with multiple managers.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param timer Pointer to the initialized timer instance.
 *
 * @retval SOFTTIMER_OK Timer registered successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Invalid pointer argument.
 * @retval SOFTTIMER_ERROR_INVALID_STATE Manager state is invalid.
 * @retval SOFTTIMER_ERROR_BUSY Manager is processing.
 * @retval SOFTTIMER_ERROR_ALREADY_REGISTERED Timer is already registered.
 * @retval SOFTTIMER_ERROR_CAPACITY_EXCEEDED Manager storage is full.
 */
softtimer_result_t softtimer_manager_add(softtimer_manager_t *manager,
                                         softtimer_t *timer);

/**
 * @brief Remove a registered software timer.
 *
 * Removing a timer does not stop or modify the timer itself.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param timer Pointer to the timer instance.
 *
 * @retval SOFTTIMER_OK Timer removed successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Invalid pointer argument.
 * @retval SOFTTIMER_ERROR_INVALID_STATE Manager state is invalid.
 * @retval SOFTTIMER_ERROR_BUSY Manager is processing.
 * @retval SOFTTIMER_ERROR_NOT_FOUND Timer is not registered.
 */
softtimer_result_t softtimer_manager_remove(softtimer_manager_t *manager,
                                            softtimer_t *timer);

/**
 * @brief Process all registered software timers.
 *
 * @param manager Pointer to the initialized manager instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @retval SOFTTIMER_OK Processing succeeded.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Manager pointer is NULL.
 * @retval SOFTTIMER_ERROR_INVALID_STATE Manager state is invalid.
 * @retval SOFTTIMER_ERROR_BUSY Manager is already processing.
 *
 * @return Timer processing error if an individual timer fails.
 *
 * @note Recursive processing and registry modifications are prohibited.
 * @note Do not reinitialize the manager from a callback.
 * @note When modifying registered timers from a callback, use the
 *       same timestamp as the current manager processing cycle.
 * @note Processing stops on the first timer error; previously
 *       processed timers are not rolled back.
 */
softtimer_result_t softtimer_manager_process(softtimer_manager_t *manager,
                                             uint32_t current_time);

/**
 * @brief Get the number of registered software timers.
 *
 * @param manager Pointer to the initialized manager instance.
 *
 * @return Number of registered timers, or zero if invalid.
 */
size_t softtimer_manager_get_count(const softtimer_manager_t *manager);

#endif /* SOFTTIMER_MANAGER_H */