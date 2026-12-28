/**
 * @file softtimer.h
 * @brief Portable non-blocking software timer library.
 *
 * SoftTimer provides hardware-independent one-shot and periodic
 * software timers without blocking execution or dynamic memory
 * allocation.
 *
 * Made by: Michal Švrček
 */

#ifndef SOFTTIMER_H
#define SOFTTIMER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * Timer expiration callback function
 *
 * @param context User-defined context passed to the callback
 */
typedef void (*softtimer_callback_t)(void *context);

/**
 * @brief Available timer operating modes.
 */
typedef enum
{
    /** Timer expires once and then stops automatically. */
    SOFTTIMER_ONE_SHOT = 0,

    /** Timer automatically repeats after each expiration. */
    SOFTTIMER_PERIODIC
} softtimer_mode_t;

/**
 * @brief Available software timer states.
 */
typedef enum
{
    SOFTTIMER_STATE_STOPPED = 0, /**< Timer is inactive. */
    SOFTTIMER_STATE_RUNNING,     /**< Timer is running. */
    SOFTTIMER_STATE_PAUSED,      /**< Timer is paused. */
    SOFTTIMER_STATE_INVALID      /**< Timer instance is invalid. */
} softtimer_state_t;

/**
 * @brief Available SoftTimer operation result codes.
 */
typedef enum
{
    SOFTTIMER_OK = 0,                   /**< Operation succeeded. */
    SOFTTIMER_ERROR_NULL_POINTER,       /**< Null pointer argument. */
    SOFTTIMER_ERROR_INVALID_INTERVAL,   /**< Invalid timer interval. */
    SOFTTIMER_ERROR_INVALID_MODE,       /**< Invalid operating mode. */
    SOFTTIMER_ERROR_INVALID_STATE,      /**< Invalid timer state. */
    SOFTTIMER_ERROR_NOT_CONFIGURED,     /**< Timer is not configured. */
    SOFTTIMER_ERROR_PENDING_EXPIRATION, /**< Timer expiration is pending. */
    SOFTTIMER_ERROR_INVALID_CAPACITY,   /**< Invalid manager capacity. */
    SOFTTIMER_ERROR_CAPACITY_EXCEEDED,  /**< Manager capacity exceeded. */
    SOFTTIMER_ERROR_ALREADY_REGISTERED, /**< Timer is already registered. */
    SOFTTIMER_ERROR_NOT_FOUND,          /**< Timer was not found. */
    SOFTTIMER_ERROR_BUSY                /**< Manager is currently processing. */
} softtimer_result_t;

/**
 * @brief Software timer instance.
 *
 * Each instance maintains its own timing information and
 * operating state.
 *
 * @note Members are managed by the library and must not be
 *       modified directly by the application.
 * @note SoftTimer does not provide internal synchronization.
 */
typedef struct
{
    uint32_t start_time;           /**< Timer start timestamp. */
    uint32_t interval;             /**< Timer interval in ticks. */
    uint32_t paused_elapsed;       /**< Elapsed time before pausing. */
    softtimer_mode_t mode;         /**< Timer operating mode. */
    softtimer_callback_t callback; /**< Expiration callback. */
    void *context;                 /**< User-defined context. */
    bool running;                  /**< Timer running state. */
    bool paused;                   /**< Timer paused state. */
} softtimer_t;

/**
 * @brief Convert a SoftTimer result code to a readable string.
 *
 * @param result Operation result code.
 *
 * @return Pointer to a static constant result description.
 *
 * @note The returned string must not be modified or freed.
 */
const char *softtimer_result_to_string(softtimer_result_t result);

/**
 * @brief Initialize a software timer instance.
 *
 * Sets the timer to its default inactive state.
 * Must be called before using the timer.
 *
 * @param timer Pointer to the timer instance.
 *
 * @retval SOFTTIMER_OK Timer initialized successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 */
softtimer_result_t softtimer_init(softtimer_t *timer);

/**
 * @brief Start or restart a software timer.
 *
 * An interval of zero or an invalid operating mode is rejected
 * without modifying the timer.
 *
 * @param timer Pointer to the initialized timer instance.
 * @param current_time Current system timestamp in ticks.
 * @param interval Timer interval in ticks.
 * @param mode Timer operating mode.
 *
 * @retval SOFTTIMER_OK Timer started successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 * @retval SOFTTIMER_ERROR_INVALID_INTERVAL Interval is zero.
 * @retval SOFTTIMER_ERROR_INVALID_MODE Operating mode is unsupported.
 */
softtimer_result_t softtimer_start(softtimer_t *timer,
                                   uint32_t current_time,
                                   uint32_t interval,
                                   softtimer_mode_t mode);

/**
 * @brief Stop a software timer.
 *
 * Preserves the timer configuration and callback while
 * discarding its current running or paused state.
 *
 * @param timer Pointer to the initialized timer instance.
 *
 * @retval SOFTTIMER_OK Timer stopped successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 *
 * @note Stopping an inactive timer is permitted.
 */
softtimer_result_t softtimer_stop(softtimer_t *timer);

/**
 * @brief Check and process timer expiration.
 *
 * A one-shot timer stops after expiration. A periodic timer
 * advances to the latest scheduled period boundary.
 *
 * Multiple missed periods are reported as a single expiration.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @return true if the timer has expired.
 * @return false if the timer has not expired or is inactive.
 *
 * @note This function modifies the timer state.
 * @note Timestamp wraparound is supported provided that
 *       less than one complete counter cycle has elapsed
 *       since the stored start timestamp.
 */
bool softtimer_expired(softtimer_t *timer, uint32_t current_time);

/**
 * @brief Check whether a software timer is running.
 *
 * @param timer Pointer to the timer instance.
 *
 * @return true if the timer is running.
 * @return false if the timer is stopped or invalid.
 */
bool softtimer_is_running(const softtimer_t *timer);

/**
 * @brief Register a timer expiration callback.
 *
 * Passing NULL as the callback disables callback execution.
 *
 * @param timer Pointer to the initialized timer instance.
 * @param callback Function called upon timer expiration.
 * @param context User-defined context passed to the callback.
 *
 * @retval SOFTTIMER_OK Callback configured successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 *
 * @note The caller retains ownership of the callback context.
 * @note Referenced context data must remain valid during callback use.
 */
softtimer_result_t softtimer_set_callback(softtimer_t *timer,
                                          softtimer_callback_t callback,
                                          void *context);

/**
 * @brief Process a software timer and execute its callback.
 *
 * Processes pending expiration and executes the registered
 * callback when available.
 *
 * @param timer Pointer to the initialized timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @retval SOFTTIMER_OK Timer processed successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 *
 * @note An inactive or unexpired timer is not an error.
 * @note Expiration is consumed even without a registered callback.
 * @note Callbacks execute synchronously and should not block.
 * @note Missed periods produce at most one callback per call.
 * @note Recursive processing of the same timer is prohibited.
 * @note Do not directly process timers registered with a manager.
 */
softtimer_result_t softtimer_process(softtimer_t *timer, uint32_t current_time);

/**
 * @brief Pause a running software timer.
 *
 * Timers with a pending expiration must be processed
 * before they can be paused.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @retval SOFTTIMER_OK Timer paused successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 * @retval SOFTTIMER_ERROR_INVALID_STATE Timer is not running.
 * @retval SOFTTIMER_ERROR_PENDING_EXPIRATION Timer expiration is pending.
 */
softtimer_result_t softtimer_pause(softtimer_t *timer, uint32_t current_time);

/**
 * @brief Resume a paused software timer.
 *
 * Preserves the elapsed time recorded before pausing.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @retval SOFTTIMER_OK Timer resumed successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 * @retval SOFTTIMER_ERROR_INVALID_STATE Timer is not paused.
 */
softtimer_result_t softtimer_resume(softtimer_t *timer, uint32_t current_time);

/**
 * @brief Restart a previously configured software timer.
 *
 * Preserves the configured interval, operating mode,
 * callback and user context.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @retval SOFTTIMER_OK Timer restarted successfully.
 * @retval SOFTTIMER_ERROR_NULL_POINTER Timer pointer is NULL.
 * @retval SOFTTIMER_ERROR_NOT_CONFIGURED Timer has no configured interval.
 */
softtimer_result_t softtimer_restart(softtimer_t *timer, uint32_t current_time);

/**
 * @brief Check whether a software timer is paused.
 *
 * @param timer Pointer to the timer instance.
 *
 * @return true if the timer is paused.
 * @return false otherwise.
 */
bool softtimer_is_paused(const softtimer_t *timer);

/**
 * @brief Get the current software timer state.
 *
 * @param timer Pointer to the timer instance.
 *
 * @return Current timer state.
 */
softtimer_state_t softtimer_get_state(const softtimer_t *timer);

/**
 * @brief Get the remaining time until timer expiration.
 *
 * For paused timers, the remaining time is calculated
 * using the elapsed time recorded before pausing.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 * @param remaining Pointer to the remaining time output.
 *
 * @return true if the remaining time was retrieved.
 * @return false if the timer is stopped or invalid.
 *
 * @note A pending expiration produces a remaining time of zero.
 * @note The output is unchanged if the function fails.
 */
bool softtimer_get_remaining(const softtimer_t *timer,
                             uint32_t current_time,
                             uint32_t *remaining);

#endif /* SOFTTIMER_H */