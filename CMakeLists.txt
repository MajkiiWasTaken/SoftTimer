cmake_minimum_required(VERSION 3.21)

project(SoftTimer
    VERSION 0.9.0
    LANGUAGES C
)

# Configure installation paths and package generation.
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Configure the required C language standard.
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Generate compilation information for language servers.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Detect whether SoftTimer is built as a standalone project.
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(SOFTTIMER_STANDALONE ON)
else()
    set(SOFTTIMER_STANDALONE OFF)
endif()

# Configure optional project components.
option(SOFTTIMER_BUILD_EXAMPLES
    "Build SoftTimer example applications"
    ${SOFTTIMER_STANDALONE}
)

option(SOFTTIMER_BUILD_TESTS
    "Build SoftTimer unit tests"
    ${SOFTTIMER_STANDALONE}
)

option(SOFTTIMER_BUILD_DOCS
    "Enable SoftTimer API documentation generation"
    OFF
)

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

# Provide a consistent namespaced library target.
add_library(SoftTimer::softtimer ALIAS softtimer)

# Require C17 for library consumers.
target_compile_features(softtimer PUBLIC
    c_std_17
)

# Expose public headers for both local and installed builds.
target_include_directories(softtimer PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Build optional example applications.
if(SOFTTIMER_BUILD_EXAMPLES)

    # Build the simulated timer example.
    add_executable(softtimer_example
        examples/main.c
    )

    target_link_libraries(softtimer_example PRIVATE
        SoftTimer::softtimer
    )

    # Build the platform-specific Linux example.
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        add_executable(softtimer_linux_example
            examples/linux.c
        )

        target_link_libraries(softtimer_linux_example PRIVATE
            SoftTimer::softtimer
        )
    endif()

endif()

# Build optional unit tests.
if(SOFTTIMER_BUILD_TESTS)

    # Enable CTest integration.
    enable_testing()

    # Build the unit test executable.
    add_executable(softtimer_tests
        tests/test_softtimer.c
    )

    target_link_libraries(softtimer_tests PRIVATE
        SoftTimer::softtimer
    )

    # Register the unit test executable with CTest.
    add_test(
        NAME SoftTimerTests
        COMMAND softtimer_tests
    )

endif()

# Generate optional API documentation.
if(SOFTTIMER_BUILD_DOCS)

    # Locate Doxygen and Graphviz.
    find_package(Doxygen REQUIRED COMPONENTS doxygen dot)

    # Generate the project-specific Doxygen configuration.
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in
        ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
        @ONLY
    )

    # Register the documentation generation target.
    add_custom_target(
        softtimer_docs

        COMMAND
            "${DOXYGEN_EXECUTABLE}"
            "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"

        WORKING_DIRECTORY
            "${CMAKE_CURRENT_SOURCE_DIR}"

        COMMENT
            "Generating SoftTimer API documentation"

        VERBATIM
    )

endif()

# Install the static library.
install(
    TARGETS softtimer
    EXPORT SoftTimerTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# Install public library headers.
install(
    FILES
        include/softtimer.h
        include/softtimer_manager.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Export the installed library target.
install(
    EXPORT SoftTimerTargets
    FILE SoftTimerTargets.cmake
    NAMESPACE SoftTimer::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SoftTimer
)

# Generate the CMake package configuration.
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/SoftTimerConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/SoftTimerConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SoftTimer
)

# Generate package version information.
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/SoftTimerConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMinorVersion
)

# Install the generated package configuration files.
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/SoftTimerConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/SoftTimerConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SoftTimer
)