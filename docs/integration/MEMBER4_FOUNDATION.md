# Member 4 – Game flow, UI, audio and integration

## Delivered

- One SFML 3.1 window and one frame loop in `src/main.cpp`.
- Per-frame input mapping and delta-time update.
- Shared game states: Welcome, Playing, Paused, LevelComplete, GameOver and Victory.
- One `RunData` source of truth for three lives, score, current level and collected coin IDs.
- UI screens for rules/controls, HUD, pause, level complete, game over and victory.
- Optional SFML Audio sound-effect manager. Missing audio files do not stop the game.
- CMake source registration, Linux SFML dependencies, and five CTest targets.
- Full integration of Player, RunSpeedController, LevelManager, CollisionManager, RunData, UI and audio in `Game`.

## Controls

| Key | Action |
|---|---|
| Enter | Start, continue, or retry after Game Over |
| Space / Up | Jump when grounded |
| Down / S | Slide under low obstacles |
| Escape / P | Pause or resume |
| R | Restart the run |
| M | Return to the welcome screen |

## Runtime flow

1. Welcome screen explains the objective and controls before play begins.
2. During play, `Game::update(dt)` updates run speed, the current level, player physics and collision checks.
3. Collision events update the shared run data: unique coins award 10 points once; enemy stomps bounce the player; hazards/enemy contact/pits remove one life.
4. Losing a life while lives remain resets the player, world scroll, enemies and run speed to the current-level start while preserving score and collected coin IDs.
5. Exiting Levels 1 or 2 opens Level Complete. Enter loads the next level. Exiting Level 3 opens Victory. Zero lives opens Game Over.
6. Restart starts a fresh Level 1 run with three lives, zero score and no collected coin IDs.

## Shared contracts

- Member 1 owns player movement. Player bounds are screen-space and the player stays at a stable screen X.
- Member 2 owns entities and collisions. CollisionManager receives the Level's world scroll offset and emits typed events.
- Member 3 owns Level/world data and the only world scroll offset. Objects remain in world coordinates.
- Member 4 owns orchestration and the only global RunData. Score/lives are not duplicated in UI or entity classes.
- The scroll offset is subtracted exactly once when rendering or collision-testing a world object.

## Verification

The integrated CMake build has five CTest targets:

- `RunDataTests`: lives, score, unique coin IDs, level progression and reset.
- `PlayerTests`: grounded jump/no double jump, slide duration/bottom anchoring, bounce, respawn/protection and speed cap/reset.
- `CollisionTests`: platform support, unique coin event, enemy stomp versus side damage, hazards, low obstacles, exit trigger, scroll conversion and pits.
- `LevelTests`: the three themed layouts, scrolling, object placement, death reset and coin persistence.
- `GameFlowTests`: start/restart, score persistence, level transitions, final victory and game over.

The latest integrated GitHub Actions workflow passed CMake configure, build and all five CTest targets on Ubuntu, Windows and macOS.

## Remaining manual acceptance

Automated CI verifies compilation and the test cases above, but it does not play the rendered game window or assess difficulty. A human play-through should still confirm jump timing, gap/obstacle beatability, visual readability and pacing on the target desktop. The current visuals are procedural SFML shapes. Custom sprites, a custom font and sound files are optional follow-on polish; no third-party assets are included.
