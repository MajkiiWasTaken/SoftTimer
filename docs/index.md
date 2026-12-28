# SoftTimer

SoftTimer is a lightweight, portable C17 library for non-blocking
software timer management in embedded systems and general-purpose
applications.

## Features

- One-shot and periodic software timers
- Timer expiration callbacks
- Pause, resume and restart operations
- Timer state and remaining time queries
- Multiple timer management
- Timestamp wraparound support
- Structured error handling
- No dynamic memory allocation
- No external runtime dependencies
- Hardware-independent implementation

## Quick Start

```c
#include "softtimer.h"

static softtimer_t timer;

void application_init(void)
{
    softtimer_init(&timer);

    softtimer_start(
        &timer,
        0,
        1000,
        SOFTTIMER_PERIODIC
    );
}

void application_process(uint32_t current_time)
{
    if (softtimer_expired(&timer, current_time))
    {
        /* Handle timer expiration. */
    }
}
```

## Architecture

SoftTimer consists of two primary modules:

- **SoftTimer Core** – individual software timer management.
- **SoftTimer Manager** – centralized processing of multiple timers.

The application provides a monotonic 32-bit timestamp.
All timing operations use the same consistent time unit.

## Platform Support

SoftTimer is designed for platform-independent integration.

- Linux
- Windows
- macOS
- STM32
- Other embedded systems with a suitable monotonic time source

Linux integration has been tested. Other platforms require
additional validation in their respective environments.

## Thread Safety

SoftTimer does not provide internal synchronization.
Applications must synchronize access from multiple threads
or interrupt contexts when necessary.

## Documentation

Use the navigation menu to explore the public API, data structures,
enumerations and source files.