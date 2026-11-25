# ADR-001: Graphics and multimedia library

- **Status:** Proposed baseline; confirm that all four team environments can build it before M0 is closed.
- **Decision:** Use SFML 3.1.0 with C++17 and CMake.
- **Date:** 25 November 2026.

## Context

SuperRun is a 2D desktop auto-runner. It needs a window, keyboard input, 2D drawing, textures, fonts and sound effects. The project is a beginner/intermediate C++ OOP assignment, so the team needs a small 2D library and a reproducible cross-platform build.

## Reasons

- SFML is designed for 2D multimedia in C++.
- SFML 3 requires C++17 and provides CMake targets.
- Pinning SFML 3.1.0 avoids different members coding against different major APIs.
- CMake FetchContent can retrieve and build the same SFML source version for each teammate.

## Consequences

- All members must use C++17 and the same SFML release.
- The first CMake configure requires internet access.
- CMake 3.28+ is used because SFML's source-build setup requires a recent CMake.
- Do not copy SFML 2 tutorials or method calls into the project.
- Revisit this decision only if a teammate cannot build the dependency; agree one replacement version/library before implementation continues.

## References

- https://www.sfml-dev.org/faq/build-use/
- https://www.sfml-dev.org/tutorials/3.1/getting-started/cmake/
- https://www.sfml-dev.org/download/sfml/3.1.0/
