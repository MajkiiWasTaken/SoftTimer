# SoftTimer – Agent Guidelines

## Project Overview

SoftTimer is a portable, non-blocking software timer library written
in C17 and designed primarily for embedded systems.

## Architecture

- Keep the library core independent of hardware and operating systems.
- Maintain separation between individual timers and timer management.
- Keep platform-specific implementations outside the library core.
- Do not introduce blocking operations.
- Do not introduce dynamic memory allocation.
- Avoid external runtime dependencies.
- Preserve deterministic and predictable library behavior.
- Consult the maintainer before significant architectural changes.

## Coding Standards

- Follow the existing `.clang-format` configuration.
- Use snake_case for functions, variables, and type names.
- Use UPPER_CASE for macros and enumeration constants.
- Use the `softtimer_` prefix for the public API.
- Prefer readable and straightforward implementations.
- Write comments and documentation in English.
- Document public interfaces in header files using Doxygen.
- Avoid unnecessary duplication and abstraction.

## Error Handling

- Validate public API input parameters.
- Use `softtimer_result_t` for operations requiring detailed error reporting.
- Use boolean return values for appropriate state and status queries.
- Preserve existing configurations when validation fails.
- Avoid silent failures.
- Do not introduce undocumented workarounds.

## Memory and Timing

- Dynamic memory allocation is prohibited.
- Memory ownership and object lifetimes must remain explicit.
- Preserve unsigned timestamp wraparound behavior.
- Avoid cumulative timing drift in periodic timers.
- Preserve existing expiration event semantics.

## Testing

- Add unit tests for new functionality and bug fixes.
- Preserve existing test coverage.
- Run all relevant tests after modifying the implementation.
- Verify strict compiler warning builds.
- Run sanitizers when applicable.
- Run clang-tidy on modified library source files.
- Keep test assertions enabled in all build configurations.

## Build System

- Use CMake as the primary build system.
- Preserve package installation and export functionality.
- Keep examples, tests, and documentation optional.
- Do not modify public build interfaces without justification.

## Documentation

- Keep API documentation synchronized with implementation changes.
- Update CHANGELOG.md for notable changes.
- Keep README.md concise and focused on the project.
- Place detailed technical explanations in the documentation.

## Git Workflow

- Follow Conventional Commits.
- Do not create commits, tags, or push changes unless requested.
- Do not introduce breaking changes without maintainer approval.
- Update project versions only when preparing an approved release.

## Agent Behavior

- Ask for clarification when requirements are ambiguous.
- Consult the maintainer before significant changes.
- Preserve existing functionality.
- Explain important technical decisions.
- Report test results and known limitations.
- Never claim successful verification without running the relevant checks.