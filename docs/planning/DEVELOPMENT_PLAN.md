# SuperRun – Four-Member Development Plan

**Baseline:** Game Design Document v1.0, 14 November 2026  
**Purpose:** divide implementation into four owned modules while keeping one compatible executable.

The detailed original handoff is available in [SuperRun_4_Member_Development_Plan_v1.0.docx](SuperRun_4_Member_Development_Plan_v1.0.docx). This Markdown file is the quick reference for day-to-day work.

## Member 1 – Player and movement system

**Owns:** `src/player/`, `assets/player/`

| Files | Responsibility |
|---|---|
| `Player.h/.cpp` | Player state, input, jump, gravity, grounded state, slide/duck, stomp bounce, damage protection and respawn behaviour. |
| `RunSpeedController.h/.cpp` | Start speed, acceleration, maximum speed, reset for a new level/respawn and current-speed access. |
| Player assets | Idle/run/jump/slide/damage animations or placeholder sprites. |

**Must test:** jump only while grounded; no double jump; slide duration; delta-time physics; speed acceleration and cap; speed reset after respawn; temporary protection.

**Does not own:** global score/lives, enemy AI, level data, menus or screen navigation.

## Member 2 – Game objects and collision system

**Owns:** `src/entities/`, `src/systems/`, `assets/enemies/`, `assets/objects/`

| Files | Responsibility |
|---|---|
| `GameObject.h/.cpp` | Common base, stable ID, object type, bounds, active state, update/draw/reset contract. |
| `Platform.h/.cpp` | Solid platform and landing support. |
| `Enemy.h/.cpp` | One basic enemy type; patrol between boundaries, turn, reset and defeated state. |
| `Coin.h/.cpp` | Unique coin ID and collected/active state; coin value is 10. |
| `Hazard.h/.cpp` | Spikes and damaging environmental hazards. |
| `LowObstacle.h/.cpp` | Designated overhead obstacle that requires sliding. |
| `Exit.h/.cpp` | Level exit trigger. |
| `CollisionManager.h/.cpp` | Check player against the active gameplay objects and return events. |
| `CollisionEvent.h` | Shared collision event types. |

**Must test:** platform landing; coin collection once; descending stomp from above; side/underside enemy damage; hazard damage; pit/bottom boundary; low-obstacle damage when not sliding; exit trigger.

**Does not own:** global RunData, game-state transitions or UI.

## Member 3 – Level and scrolling-world system

**Owns:** `src/world/`, `assets/backgrounds/`

| Files | Responsibility |
|---|---|
| `Level.h/.cpp` | Current level world, objects, scroll offset, spawn point, update/draw and reset after death. |
| `LevelManager.h/.cpp` | Load Level 1/2/3, current-level selection, next-level transition and level lifecycle. |
| `LevelData.h/.cpp` | Data-driven placements for platforms, enemies, coins, hazards, low obstacles, spawn and exit. |
| `Background.h/.cpp` | Country/landmark background rendering; optional parallax. |
| Background assets | Paris/Eiffel Tower, Giza/Pyramids and Japan/Mount Fuji artwork. |

**Must test:** all three finite levels; world-to-screen conversion; scrolling speed; object placement; exit positions; reset of world/enemies/scrolling; preserving collected coin IDs; beatability at maximum speed.

**Does not own:** player physics, global lives/score or interface screens. Landmarks are decorative and never collision objects.

## Member 4 – Game flow, UI, audio and integration

**Owns:** `src/main.cpp`, `src/core/`, `src/ui/`, `src/audio/`, `CMakeLists.txt`, build/docs integration, UI/audio assets.

| Files | Responsibility |
|---|---|
| `main.cpp` | Window, one main loop, input polling, delta time and update/draw orchestration. |
| `Game.h/.cpp` | Application/game orchestration and state transitions. |
| `GameState.h` | Welcome, Playing, Paused, LevelComplete, GameOver, Victory. |
| `RunData.h` | One source of truth for lives, score, current level and collected coin IDs. |
| `GameConfig.h` | Agreed tuning settings and viewport configuration. Values are approved by the team. |
| `InputState.h` | Per-frame jump, slide, pause and menu input. |
| `UIManager.h/.cpp` | Welcome/rules screen, HUD, Pause, Level Complete, Game Over and Victory screens. |
| `AudioManager.h/.cpp` | Required sound-effect triggers; background music is optional for the first build. |
| `CMakeLists.txt` / README | Source list, dependency/build setup, clean-checkout instructions. |

**Must test:** all screen transitions; fresh-run reset; lives/score/coin persistence; pause/resume; level progression; victory/game over; clean build and launch.

**Member 4 foundation status:** the window loop, `GameState`, `RunData`, `GameConfig`, `InputState`, UI screens, optional audio effect manager and CTest target are implemented. `Game::collectCoin`, `notifyPlayerDamaged` and `notifyLevelCompleted` are the event hooks for the other modules. The update loop remains the integration seam until the Member 1-3 placeholders expose their agreed interfaces; Member 4 does not reimplement player physics, entities, collisions or level scrolling.

**Does not own:** a second Player, Level, CollisionManager, or separate score/lives copies inside UI screens.

## Shared architecture contract

Agree and freeze these names/meanings before parallel implementation. Signatures can be refined together, but the responsibilities cannot be changed silently.

| Shared item | Primary owner | Meaning |
|---|---|---|
| `GameState` | Member 4 | `Welcome`, `Playing`, `Paused`, `LevelComplete`, `GameOver`, `Victory`. |
| `RunData` | Member 4 | `lives = 3`, `score = 0`, current level and collected coin IDs. |
| `GameConfig` | Member 4; all approve values | Viewport, speed start/acceleration/cap, jump, gravity, slide and protection durations. |
| `InputState` | Member 4 | Per-frame `jumpPressed`, `slidePressed`, `pausePressed` and menu input. |
| `GameObject` family | Member 2 | Stable ID, object type, bounds, active state and update/draw/reset contract. |
| `CollisionEvent` | Member 2; consumed by 4 | `CoinCollected`, `PlayerDamaged`, `EnemyStomped`, `ExitReached`; optional landing event if needed. |
| `LevelData` / level IDs | Member 3 | Stable Level 1/2/3 data, object placements, spawn and exit positions. |

### Conceptual public interfaces

- `Player`: `update(dt, input)`, `draw(target)`, `getBounds()`, `isGrounded()`, `isDescending()`, `isSliding()`, `isProtected()`, `landOn(...)`, `stompBounce()`, `respawn(...)`, `resetForLevel(config)`.
- `RunSpeedController`: `update(dt)`, `getCurrentSpeed()`, `resetForLevel(config)`.
- `GameObject`: `getId()`, `getType()`, `getBounds()`, `isActive()`, `setActive(...)`, `update(...)`, `draw(...)`, `reset()`.
- `CollisionManager`: `checkPlayerCollisions(player, activeObjects, levelBottom) -> events`.
- `Level`: `load(levelId, collectedCoinIds)`, `update(dt, worldSpeed)`, `draw(target)`, `getObjects()`, `getSpawnPoint()`, `resetAfterDeath(collectedCoinIds)`.
- `RunData` / `Game`: `resetRun()`, `addScore(points)`, `loseLife()`, `rememberCoin(id)`, `loadNextLevel()`, `setState(...)`.

## Non-negotiable engineering rules

1. Use C++17 and one agreed SFML 3.1.0 version. Do not mix SFML 2.x and 3.x APIs.
2. Use delta time in seconds for movement, acceleration, timers and patrol behaviour.
3. Keep tuning values in `GameConfig`; avoid duplicated magic numbers.
4. Give every world object a stable unique ID, especially coins (for example `L1_COIN_01`).
5. Store world objects in world coordinates. `Level` owns one `scrollOffset`; screen X is `worldX - scrollOffset`. Apply the offset exactly once.
6. Player stays around a stable screen X; the world scrolls right-to-left.
7. Background parallax, if implemented, does not participate in collisions.
8. Avoid circular includes and duplicate `main()` functions. Only Member 4 owns `main.cpp` and the build entry point.
9. A PR must compile and include a short test checklist. Review and integration are shared responsibilities.

## Integration milestones

| Milestone | Deliverable | Exit criteria |
|---|---|---|
| M0 – Team setup | Repository, environment, class diagram, common interfaces, empty build | All four members clone and build the starter. |
| M1 – Module stubs | Header/source skeletons and module-level placeholder tests | Every merged module still builds. |
| M2 – First playable slice | One test level with auto-run, jump, slide, platform, coin, enemy, hazard, low obstacle and exit | The player can complete the test course and all interaction types work. |
| M3 – Complete game | Paris, Giza and Fuji levels; UI, persistence, audio and reset flows | A complete run reaches Victory or Game Over. |
| M4 – Evaluation freeze | Clean build, README, testing and final asset audit | Another member can clone and demonstrate the game from scratch. |
