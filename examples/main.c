/**
 * @file main.c
 * @brief Demonstration of the software timer manager.
 */

#include <stdio.h>

#include "softtimer.h"
#include "softtimer_manager.h"

#define TIMER_CAPACITY 4

static softtimer_manager_t manager;

static softtimer_t timer_a;
static softtimer_t timer_b;

static softtimer_t *timer_storage[TIMER_CAPACITY];

/**
 * @brief Print the name of an expired timer.
 */
static void timer_callback(void *context)
{
    const char *name = context;

    printf("%s expired!\n", name);
}

int main(void)
{
    static char name_a[] = "Timer A";
    static char name_b[] = "Timer B";

    if (!softtimer_manager_init(
        &manager,
        timer_storage,
        TIMER_CAPACITY
    ))
    {
        return 1;
    }

    softtimer_init(&timer_a);
    softtimer_init(&timer_b);

    softtimer_set_callback(&timer_a, timer_callback, name_a);
    softtimer_set_callback(&timer_b, timer_callback, name_b);

    if (!softtimer_manager_add(&manager, &timer_a) ||
        !softtimer_manager_add(&manager, &timer_b))
    {
        return 1;
    }

    softtimer_start(&timer_a, 0, 500, SOFTTIMER_PERIODIC);
    softtimer_start(&timer_b, 0, 2000, SOFTTIMER_ONE_SHOT);

    printf(
        "Registered timers: %zu\n",
        softtimer_manager_get_count(&manager)
    );

    for (uint32_t now = 0; now <= 3000; now += 100)
    {
        printf("Time: %u ms\n", (unsigned)now);

        softtimer_manager_process(&manager, now);
    }

    return 0;
}