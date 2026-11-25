# SuperRun – shared instructions for coding agents

## Project baseline

SuperRun is a single-player 2D cartoon auto-runner platform game in C++17 using SFML 3.1.0. The camera/viewport is fixed; the level scrolls from right to left. The approved GDD v1.0 is the authority for gameplay behaviour.

## Read before changing code

- `README.md`
- `docs/design/SuperRun_Game_Design_Document_v1.0.pdf`
- `docs/planning/DEVELOPMENT_PLAN.md`
- `docs/architecture/CLASS_DIAGRAM.md`
- This file

## Ownership

- Member 1: `src/player/` and `assets/player/`
- Member 2: `src/entities/`, `src/systems/`, `assets/enemies/`, `assets/objects/`
- Member 3: `src/world/`, `assets/backgrounds/`
- Member 4: `src/main.cpp`, `src/core/`, `src/ui/`, `src/audio/`, CMake and integration docs

Do not edit another member's module without coordinating with its owner. Shared interface changes require team agreement.

## Non-negotiable gameplay rules

- Automatic forward running; no manual horizontal movement or reverse.
- Jump only while grounded; no double jump in v1.0.
- Slide under designated low obstacles; running continues during slide.
- Exactly 3 lives at the beginning of a fresh run.
- Every coin is worth exactly 10 points.
- A successful stomp requires the player to be descending and hit the enemy's upper area; the enemy is defeated and the player bounces.
- Side or underside enemy contact, spikes/damaging hazards and falling below the level boundary cost one life.
- Respawn at the beginning of the current level. Preserve score and collected coin IDs; reset enemies and scrolling; reset run speed to that level's start speed; grant brief visible protection.
- Lives and score carry between levels. Level 3 completion means Victory. Zero lives means Game Over.
- Background landmarks are decorative only and must not participate in collisions.

## Engineering rules

- Use C++17 and the pinned SFML 3.1.0 dependency.
- Use delta time in seconds for movement, acceleration, timers and patrols.
- Use one shared world scroll offset. Convert world to screen coordinates once: `screenX = worldX - scrollOffset`.
- Store tuning values in `GameConfig`; avoid unexplained magic numbers.
- Give every world object a stable unique ID. Coins need IDs such as `L1_COIN_01` so collected coins stay collected after respawn.
- Keep headers/source files paired where practical. Avoid circular includes and duplicate `main()` functions.
- Keep code readable and appropriate for a student team project. Prefer small methods and clear ownership over unnecessary abstractions.

## Before completing a task

1. Build the project.
2. Test the acceptance criteria for the Issue.
3. List every created/modified file.
4. Explain assumptions and integration points.
5. Report anything not implemented or not tested.
6. Never claim a build or test passed unless it was actually run.
