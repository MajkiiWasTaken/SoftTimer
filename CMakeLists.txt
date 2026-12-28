cmake_minimum_required(VERSION 3.16)

project(SoftTimer
    VERSION 0.4.0
    LANGUAGES C
)

# Configure the required C language standard.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Generate compilation information for language servers.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build the SoftTimer static library.
add_library(softtimer STATIC
    src/softtimer.c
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