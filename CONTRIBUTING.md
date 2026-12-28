# Contributing to SoftTimer

Contributions to SoftTimer are welcome.

The project prioritizes portability, predictable behavior, code quality,
and maintainability. Contributions should respect these principles.

## Development Requirements

- C17-compatible compiler
- CMake 3.21 or newer
- Git
- Clang-format and clang-tidy recommended

## Coding Standards

- Follow the provided `.clang-format` configuration.
- Use snake_case for functions, variables, and type names.
- Use UPPER_CASE for macros and enumeration constants.
- Write source code comments and documentation in English.
- Document public interfaces using Doxygen.
- Avoid dynamic memory allocation and blocking operations.
- Keep platform-specific code separate from the library core.

## Development Workflow

1. Fork the repository or create a feature branch.
2. Implement the proposed changes.
3. Add or update relevant unit tests.
4. Format and analyze the modified source code.
5. Verify that all tests pass.
6. Submit a pull request describing the changes.

## Testing

All contributions affecting library functionality should include relevant
tests and must pass the existing test suite.

```bash
cmake -S . -B build \
    -DSOFTTIMER_WARNINGS_AS_ERRORS=ON

cmake --build build

ctest --test-dir build --output-on-failure
```

## Commit Messages

SoftTimer follows the Conventional Commits specification.

Examples:

- `feat: add timer functionality`
- `fix: correct timer expiration handling`
- `refactor: simplify manager validation`
- `test: extend wraparound coverage`
- `docs: update API documentation`
- `chore: update build configuration`

## API Compatibility

Changes affecting public interfaces or documented behavior should clearly
describe their compatibility impact.

Breaking changes require particular consideration and maintainer approval.

## License

Contributions are distributed under the MIT License, consistent with the
project's licensing terms.