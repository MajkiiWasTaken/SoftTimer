/**
 * @file softtimer_example.c
 * @brief Demonstration of SoftTimer integration with STM32 HAL.
 *
 * @note This example is intended exclusively for STM32 projects
 *       with a configured STM32 HAL environment.
 *
 *       Define SOFTTIMER_STM32_EXAMPLE to enable this example
 *       when integrating it into an STM32 application.
 *
 *       This example is disabled by default in standalone
 *       SoftTimer builds.
 */

#ifdef SOFTTIMER_STM32_EXAMPLE

#include "main.h"
#include "softtimer_example.h"

#include "softtimer.h"
#include "softtimer_manager.h"

#define TIMER_CAPACITY 4
#define LED_INTERVAL_MS 500

static softtimer_manager_t manager;

static softtimer_t led_timer;
static softtimer_t *timer_storage[TIMER_CAPACITY];

/**
 * @brief Toggle the configured LED output.
 *
 * @param context Unused callback context.
 */
static void led_callback(void *context)
{
    (void)context;

    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
}

bool softtimer_example_init(void)
{
    /* Initialize the software timer manager. */
    if (softtimer_manager_init(
        &manager,
        timer_storage,
        TIMER_CAPACITY
    ) != SOFTTIMER_OK)
    {
        return false;
    }

    /* Initialize the LED timer instance. */
    if (softtimer_init(&led_timer) != SOFTTIMER_OK)
    {
        return false;
    }

    /* Register the LED expiration callback. */
    if (softtimer_set_callback(
        &led_timer,
        led_callback,
        NULL
    ) != SOFTTIMER_OK)
    {
        return false;
    }

    /* Register the LED timer with the manager. */
    if (softtimer_manager_add(
        &manager,
        &led_timer
    ) != SOFTTIMER_OK)
    {
        return false;
    }

    /* Start the timer using the STM32 HAL time base. */
    if (softtimer_start(
        &led_timer,
        HAL_GetTick(),
        LED_INTERVAL_MS,
        SOFTTIMER_PERIODIC
    ) != SOFTTIMER_OK)
    {
        return false;
    }

    return true;
}

void softtimer_example_process(void)
{
    softtimer_result_t result = softtimer_manager_process(
        &manager,
        HAL_GetTick()
    );

    /* Delegate processing failures to the application error handler. */
    if (result != SOFTTIMER_OK)
    {
        Error_Handler();
    }
}

#endif /* SOFTTIMER_STM32_EXAMPLE */