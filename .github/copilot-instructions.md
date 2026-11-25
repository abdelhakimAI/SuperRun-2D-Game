# GitHub Copilot instructions

Follow the repository-wide instructions in `AGENTS.md` and `CLAUDE.md`. The approved GDD v1.0 and `docs/architecture/CLASS_DIAGRAM.md` define the project's behaviour and architecture.

Use C++17 and SFML 3.1.0. Respect member ownership and do not independently change shared interfaces. Use delta time for movement and timers, one world-scroll offset, stable IDs for every object, and `GameConfig` for tuning values. Keep code beginner-readable, avoid unnecessary abstractions, and never invent gameplay mechanics that are not in the GDD.
