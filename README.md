
# SoftTimer

**Portable, non-blocking software timer library for embedded systems, written in C17.**

## Overview

SoftTimer provides a lightweight, hardware-independent approach to software timer management. It is designed for embedded applications that require predictable timing behavior, explicit resource management, and non-blocking execution without introducing dependencies on a particular operating system, hardware abstraction layer, or real-time scheduling framework.

The library operates on an application-provided time base, allowing seamless integration into bare-metal firmware, RTOS-based applications, and general-purpose operating systems.

## Key Features

- One-shot and periodic software timers.
- Callback-based expiration handling with user-defined context.
- Timer pause, resume, restart, and state inspection.
- Centralized management of multiple independent timers.
- Rollover-aware 32-bit timestamp arithmetic.
- Drift-resistant periodic scheduling.
- Structured error reporting.
- Static memory management without heap allocation.
- No external runtime dependencies.

## Design Philosophy

SoftTimer follows three fundamental principles: portability, predictability, and simplicity.

The library does not own the system clock, create background threads, or perform blocking operations. Instead, timer processing remains under the explicit control of the application, making its behavior predictable and suitable for resource-constrained embedded environments.

## Installation & Integration

SoftTimer requires a C17-compatible compiler and CMake 3.21 or newer.

The library can be integrated directly into an existing CMake project:

```cmake
add_subdirectory(external/SoftTimer)

target_link_libraries(my_application PRIVATE
    SoftTimer::softtimer
)
```

Alternatively, an installed package can be consumed through `find_package()`:

```cmake
find_package(SoftTimer CONFIG REQUIRED)

target_link_libraries(my_application PRIVATE
    SoftTimer::softtimer
)
```

## Build & Verification

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The development workflow incorporates strict compiler diagnostics, unit testing, static analysis, AddressSanitizer, and UndefinedBehaviorSanitizer.

## Documentation

Comprehensive API documentation, including function references, data structures, return codes, and source-level call graphs, is generated using Doxygen.

For an introduction to the library, see the [documentation overview](docs/index.md).

To generate the complete API reference:

```bash
cmake -S . -B build-docs -DSOFTTIMER_BUILD_DOCS=ON
cmake --build build-docs --target softtimer_docs
```

The generated documentation is available at `build-docs/docs/html/index.html`.

## Platform Independence

SoftTimer is designed to operate wherever a suitable monotonic time source is available. The core library remains independent of platform-specific services, enabling integration across microcontroller architectures and operating systems.

Timer processing is cooperative, and synchronization across threads or interrupt contexts remains the responsibility of the integrating application.

## Development

SoftTimer prioritizes maintainability, clear public interfaces, consistent coding conventions, and verifiable behavior.

All development is guided by a commitment to keeping the library lightweight, transparent, and suitable for embedded software engineering.

## Author

**Michal Švrček**

## License

SoftTimer is open-source software released under the MIT License.

See the [LICENSE](LICENSE) file for the full license text.