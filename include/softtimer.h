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
 * @brief Software timer instance.
 *
 * Each instance maintains its own timing information and
 * operating state.
 */
typedef struct
{
    uint32_t start_time;            /**< Timer start timestamp. */
    uint32_t interval;              /**< Timer interval in ticks. */
    softtimer_mode_t mode;          /**< Timer operating mode. */
    softtimer_callback_t callback;  /**< Expiration callback. */
    void *context;                  /**< User-defined context */
    bool running;                   /**< Timer running state. */
} softtimer_t;

/**
 * @brief Initialize a software timer instance.
 *
 * Sets the timer to its default inactive state.
 * Must be called before using the timer.
 *
 * @param timer Pointer to the timer instance.
 */
void softtimer_init(softtimer_t *timer);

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
 */
void softtimer_start(
    softtimer_t *timer,
    uint32_t current_time,
    uint32_t interval,
    softtimer_mode_t mode
);

/**
 * @brief Stop a running software timer.
 *
 * The timer configuration is preserved, but expiration
 * events are no longer generated.
 *
 * @param timer Pointer to the timer instance.
 */
void softtimer_stop(softtimer_t *timer);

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
bool softtimer_expired(
    softtimer_t *timer,
    uint32_t current_time
);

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
 */
void softtimer_set_callback(softtimer_t *timer, softtimer_callback_t callback, void *context);

/**
 * @brief Process a software timer and execute its callback.
 *
 * Checks the timer for expiration and executes the registered
 * callback if an expiration event occurs.
 *
 * @param timer Pointer to the timer instance.
 * @param current_time Current system timestamp in ticks.
 *
 * @note Callbacks execute synchronously and should not block.
 * @note Missed periods produce at most one callback per call.
 */
void softtimer_process(softtimer_t *timer, uint32_t current_time);

#endif /* SOFTTIMER_H */