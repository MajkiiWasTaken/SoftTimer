# Changelog

All notable changes to SoftTimer are documented in this file.

The project follows Semantic Versioning and the Keep a Changelog format.

## [1.0.0]

First stable release of SoftTimer.

### Added

- Extended timestamp wraparound tests.
- Maximum timer interval test.
- Callback deactivation test.
- Additional invalid argument tests.

### Changed

- Stabilized the public API.
- Improved API documentation and ownership requirements.
- Extended Timer Manager processing protection tests.

### Fixed

- Inconsistent manager state validation.
- Incorrect documentation of operation result codes.
- Unused standard library include.

## [0.9.0]

### Added

- CMake package installation and export support.
- Namespaced CMake target for external integration.
- Optional example, test, and documentation build configurations.
- Doxygen API documentation.
- Cross-platform GitHub Actions workflow.
- Clang-format and clang-tidy configuration.
- Project and contribution documentation.

### Changed

- Improved build system organization.
- Increased the minimum CMake version to 3.21.

## [0.8.0]

### Added

- Structured operation result codes.
- Human-readable error descriptions.
- Timer Manager error reporting.
- AddressSanitizer and UndefinedBehaviorSanitizer support.
- Strict compiler warning configurations.
- Extended error handling tests.

### Changed

- Unified return values for timer and manager operations.
- Improved input validation and error reporting.
- Preserved test assertions in Release builds.

## [0.7.0]

### Added

- Real-time Linux integration example.
- STM32 HAL integration example.
- Recursive manager processing test.

## [0.6.0]

### Added

- Centralized Timer Manager.
- Timer registration and removal.
- Configurable manager capacity.
- Duplicate registration protection.
- Recursive processing protection.

## [0.5.0]

### Added

- Timer state reporting.
- Remaining time calculation.
- Extended timing and wraparound tests.

## [0.4.0]

### Added

- Timer pause and resume functionality.
- Timer restart functionality.
- Invalid state transition validation.

## [0.3.0]

### Added

- Timer expiration callbacks.
- User-defined callback context.
- Callback-based timer processing.

## [0.2.0]

### Added

- Periodic software timers.
- Drift-resistant periodic scheduling.

## [0.1.0]

### Added

- Initial software timer implementation.
- Non-blocking one-shot timers.
- Timer initialization, start and stop operations.
- Timestamp wraparound support.
- Initial CMake build system.
- Basic unit tests.