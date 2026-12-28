cmake_minimum_required(VERSION 3.16)

project(SoftTimer
    VERSION 0.8.0
    LANGUAGES C
)

# Configure the required C language standard.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Generate compilation information for language servers.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Configure optional code quality checks.
option(SOFTTIMER_ENABLE_WARNINGS
    "Enable strict compiler warnings"
    ON
)

option(SOFTTIMER_WARNINGS_AS_ERRORS
    "Treat compiler warnings as errors"
    OFF
)

option(SOFTTIMER_ENABLE_SANITIZERS
    "Enable AddressSanitizer and UndefinedBehaviorSanitizer"
    OFF
)

# Configure GCC and Clang compiler diagnostics.
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")

    if(SOFTTIMER_ENABLE_WARNINGS)
        add_compile_options(
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow
            -Wconversion
            -Wsign-conversion
            -Wstrict-prototypes
            -Wmissing-prototypes
        )
    endif()

    if(SOFTTIMER_WARNINGS_AS_ERRORS)
        add_compile_options(-Werror)
    endif()

endif()

# Enable runtime memory and undefined behavior checks.
if(SOFTTIMER_ENABLE_SANITIZERS)

    if(CMAKE_CROSSCOMPILING)
        message(FATAL_ERROR
            "Sanitizers require a supported native build environment."
        )
    endif()

    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -fno-sanitize-recover=all
        )

        add_link_options(
            -fsanitize=address,undefined
        )
    else()
        message(FATAL_ERROR
            "Sanitizers are not supported by the selected compiler."
        )
    endif()

endif()

# Build the SoftTimer static library.
add_library(softtimer STATIC
    src/softtimer.c
    src/softtimer_manager.c
)

# Expose public library headers to consumers.
target_include_directories(softtimer PUBLIC
    include
)

# Build the example application.
add_executable(softtimer_example
    examples/main.c
)

target_link_libraries(softtimer_example PRIVATE
    softtimer
)

# Enable CTest integration.
enable_testing()

# Build the unit test executable.
add_executable(softtimer_tests
    tests/test_softtimer.c
)

target_link_libraries(softtimer_tests PRIVATE
    softtimer
)

# Register the unit test executable with CTest.
add_test(
    NAME SoftTimerTests
    COMMAND softtimer_tests
)

# Build the platform-specific Linux example.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_executable(softtimer_linux_example
        examples/linux.c
    )

    target_link_libraries(softtimer_linux_example PRIVATE
        softtimer
    )
endif()
