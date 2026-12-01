# SuperRun – Project Status

**Updated:** 1 December 2026  
**Repository:** [abdelhakimAI/SuperRun-2D-Game](https://github.com/abdelhakimAI/SuperRun-2D-Game)  
**Main branch:** integrated four-member game

## Overall status

**Implementation and CI: DONE**

All four member modules are implemented, integrated and merged into `main`. The refreshed integrated PR passed the GitHub Actions matrix on Ubuntu, Windows and macOS. Each platform configured CMake, built the executable and ran all five CTest targets successfully.

**Remaining evaluation step:** launch the game on a desktop and complete the [manual play-through checklist (#10)](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/10). CI does not evaluate keyboard feel, readability, timing or level difficulty.

## Member task board

| Member | Task | Result | PR | Task Issue |
|---|---|---|---|---|
| Member 1 | Player movement and run speed | **Done** | [PR #5 – merged](https://github.com/abdelhakimAI/SuperRun-2D-Game/pull/5) | [#2 – closed as completed](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/2) |
| Member 2 | Entities and collision system | **Done** | [PR #6 – merged](https://github.com/abdelhakimAI/SuperRun-2D-Game/pull/6) | [#3 – closed as completed](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/3) |
| Member 3 | Three levels, world scrolling and backgrounds | **Done** | [PR #7 – merged](https://github.com/abdelhakimAI/SuperRun-2D-Game/pull/7) | [#4 – closed as completed](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/4) |
| Member 4 | Main loop, state flow, UI, audio, build and integration | **Done** | [PR #1 – merged](https://github.com/abdelhakimAI/SuperRun-2D-Game/pull/1), final integration in [PR #7](https://github.com/abdelhakimAI/SuperRun-2D-Game/pull/7) | [#8 – closed as completed](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/8) |

## Integrated CI

- [Integrated build and tests – run #18](https://github.com/abdelhakimAI/SuperRun-2D-Game/actions/runs/46552207366): **success**.
- Ubuntu: configure, build and all five tests passed.
- Windows: configure, build and all five tests passed.
- macOS: configure, build and all five tests passed.

## Automated test coverage

| CTest target | Main coverage |
|---|---|
| `RunDataTests` | Three lives, score, unique coin IDs, 10-point award, level progression and reset |
| `PlayerTests` | Grounded-only jump, no double jump, gravity/landing, slide, bounce, protection and speed cap |
| `CollisionTests` | Platform support, coin collection, enemy stomp/side damage, hazards, low obstacles, exit and pits |
| `LevelTests` | Paris/Egypt/Japan data, scrolling, object placement, death reset and coin persistence |
| `GameFlowTests` | Start/restart, score persistence, level progression, Victory and Game Over |

## Run the game

Build instructions and dependencies are in the [README](../../README.md) and [Environment Guide](../environment/ENVIRONMENT.md).

After building:

- Windows: `build\\bin\\Debug\\SuperRun.exe`
- Linux/macOS: `./build/bin/SuperRun`

Controls:

| Key | Action |
|---|---|
| Enter | Start / continue |
| Space / Up | Jump |
| Down / S | Slide |
| Escape / P | Pause / resume |
| R | Restart |
| M | Main menu |

## Known polish limitations

- The current player, enemies, coins, platforms, hazards, exits and landmarks are drawn with procedural SFML shapes. They are functional placeholders, not finished sprite artwork.
- The audio manager is implemented, but no sound files are shipped; add licensed files under `assets/audio/` to hear effects.
- The UI searches for a project font and common system font paths. A bundled font can be added later.
- No manual gameplay session has been performed by CI. The user/team should now test the game window and report any issues before the evaluation freeze.

## GitHub task tracking

Member 1-4 implementation tasks are closed as completed after their PRs were merged. The manual play-through acceptance Issue [#10](https://github.com/abdelhakimAI/SuperRun-2D-Game/issues/10) remains open for the team to run and report. This status page is the consolidated Project section for the repository. The GitHub Projects (v2) board itself is not exposed by the connected repository operations, so its columns were not directly edited; the corresponding Issues and this tracked project page reflect the completed task states.
