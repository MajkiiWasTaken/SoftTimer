/**
 * @file softtimer_example.h
 * @brief STM32 software timer integration example.
 */

#ifndef SOFTTIMER_EXAMPLE_H
#define SOFTTIMER_EXAMPLE_H

#include <stdbool.h>

/**
 * @brief Initialize the STM32 timer example.
 *
 * @return true if initialization succeeded.
 * @return false otherwise.
 */
bool softtimer_example_init(void);

/**
 * @brief Process the STM32 timer example.
 *
 * Must be called regularly from the application main loop.
 */
void softtimer_example_process(void);

#endif /* SOFTTIMER_EXAMPLE_H */