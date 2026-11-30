# Member 4 foundation and integration contract

## Implemented

- One SFML window and one frame loop in `src/main.cpp`.
- Per-frame, edge-triggered keyboard data in `src/core/InputState.h`.
- Shared game states in `src/core/GameState.h`.
- Run-wide lives, score, level and collected coin IDs in `src/core/RunData.h`.
- Viewport and provisional gameplay tuning values in `src/core/GameConfig.h`.
- Welcome/rules, HUD, pause, level complete, game over and victory screens in `src/ui/`.
- Optional sound-effect loading/playback in `src/audio/`.
- CMake source registration, SFML Audio linkage and a CTest unit test for RunData.

## Controls

| Key | Action |
|---|---|
| Enter | Start, continue, retry after Game Over |
| Space / Up | Jump input for the Player module |
| Down / S | Slide input for the Player module |
| Escape / P | Pause or resume |
| R | Restart the run |
| M | Return to the welcome screen |

## Integration hooks for Members 1-3

The public methods on `Game` are the boundary for systems owned by the other members:

- `collectCoin(coinId)`: call once for a `CoinCollected` event. The run state remembers the stable ID and awards exactly 10 points only once.
- `notifyPlayerDamaged()`: call for a confirmed `PlayerDamaged` event. It removes one shared life and changes to Game Over at zero lives. When lives remain, the Player/Level modules still own the actual respawn, enemy reset, scroll reset and protection period.
- `notifyLevelCompleted()`: call when the current Level reports its exit reached. It opens Level Complete for Levels 1-2 and Victory for Level 3.

`Game::update(dt)` is deliberately the single orchestration point for Player, LevelManager and CollisionManager updates, but those calls are not fabricated here: the corresponding Member 1-3 headers are still TODO placeholders on the base branch. Connect them after the team agrees their real method signatures. Do not duplicate movement, world scrolling, entities or collision logic in Member 4.

## Tuning and assets

The 1280x720 viewport follows the starter window. Speed, jump, gravity, slide and protection values in `GameConfig.h` are provisional; the GDD leaves exact tuning to team agreement. Confirm them with the Player and Level owners before tuning gameplay.

A project font can be placed at `assets/fonts/SuperRun.ttf`. The UI also tries common system font locations. Sound effects are optional and are loaded only when matching files exist in `assets/audio/`: `jump.wav`, `slide.wav`, `coin.wav`, `stomp.wav`, `hurt.wav` and `level_complete.wav`. Record each external asset and its license in `assets/ASSET_CREDITS.md`.

## Verification

- `RunDataTests` covers fresh-run defaults, exactly 10 points per unique coin, duplicate coin suppression, score validation, life decrement, three-level progression and full reset.
- The GitHub Actions matrix configures and builds on Ubuntu, Windows and macOS, then runs CTest.
- A complete playable run is not claimed until the Player, entities/collision and world modules have been implemented and connected.
