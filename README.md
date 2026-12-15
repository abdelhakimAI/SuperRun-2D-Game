# SuperRun

**A 2D cartoon auto-runner platform game built with C++ and SFML.**

SuperRun is a four-member university team project. The player runs forward automatically through three finite, themed levels inspired by famous places around the world. The player controls jump and slide timing to collect coins, avoid hazards, and defeat enemies by stomping them from above.

> **Project status:** All four member modules are implemented and integrated. The latest GitHub Actions workflow passed the CMake build and all five CTest targets on Ubuntu, Windows and macOS. The remaining step is a hands-on play-through on a desktop machine to review game feel and balance. See [Project Status](docs/project/PROJECT_STATUS.md).

## 1. Official project documents

The documents in this repository are the team's shared reference. Read them before implementing a feature.

| Document | Purpose |
|---|---|
| [Game Design Document (DOCX)](docs/design/SuperRun_Game_Design_Document_v1.0.docx) | Full approved game vision, controls, rules, levels, screens, flowcharts and acceptance criteria. |
| [Game Design Document (PDF)](docs/design/SuperRun_Game_Design_Document_v1.0.pdf) | Read-only/shareable version of the GDD. |
| [Four-Member Development Plan (DOCX)](docs/planning/SuperRun_4_Member_Development_Plan_v1.0.docx) | Detailed responsibilities, interfaces, development milestones and integration workflow. |
| [Development Plan (Markdown)](docs/planning/DEVELOPMENT_PLAN.md) | Repository-friendly summary of the four work packages and ownership. |
| [Class Diagram](docs/architecture/CLASS_DIAGRAM.md) | Editable Mermaid UML diagram rendered by GitHub. |
| [Environment Requirements](docs/environment/ENVIRONMENT.md) | Required tools, compiler versions and build instructions. |

**Single source of truth:** the GDD v1.0 defines gameplay behaviour. The development plan defines ownership and integration responsibilities. If code or an asset conflicts with an approved document, stop and discuss the change; do not silently change the design.

## 2. Project status and member tasks

See the [Project Status page](docs/project/PROJECT_STATUS.md) for the completed Member 1-4 tasks, merged pull requests, CI workflow and remaining manual play-test. The task Issues are closed as completed.

## 3. Game summary and frozen rules

- **Genre:** 2D side-view platformer / auto-runner.
- **Mode:** Single-player, offline.
- **Camera:** Fixed viewport. The world moves from right to left; the camera does not follow, pan or zoom.
- **Player controls:** Jump and slide. Horizontal movement and running speed are automatic.
- **Levels:** Three finite levels: Paris Run (France / Eiffel Tower), Desert Dash (Egypt / Giza Pyramids), and Fuji Finale (Japan / Mount Fuji).
- **Lives:** Three shared lives for the whole run.
- **Score:** Each coin adds exactly 10 points.
- **Enemy:** One basic enemy type patrols horizontally. A descending hit on its upper side defeats it and bounces the player. Side or underside contact damages the player.
- **Hazards:** Spikes/damaging hazards, pits and low overhead obstacles. The player slides under designated low obstacles.
- **Respawn:** At the beginning of the current level, with a short visible protection period. Score and collected coin IDs persist; enemies and scroll position reset; run speed returns to that level's start speed.
- **Progression:** Level Complete screen with Continue after Levels 1 and 2. Level 3 ends in Victory. Zero lives opens Game Over.
- **Fresh run:** Start Game, Retry or Play Again resets to Level 1, three lives, zero score and no collected coin IDs.

The exact acceleration, maximum speed, jump strength, gravity, slide duration and protection duration are tuning values. Keep them in `GameConfig`; agree on and test values as a team.

## 4. Repository structure and ownership

The comments below show the primary owner. Ownership means the member leads implementation and review; changes to shared interfaces still require team agreement.

```text
SuperRun/
│
├── README.md                              # Shared entry point
├── CONTRIBUTING.md                        # Git / branch / PR rules
├── AGENTS.md                              # Shared instructions for coding agents
├── CLAUDE.md                              # Claude Code points to shared rules
├── .gitignore
├── .editorconfig
├── CMakeLists.txt                         # Member 4 – build and integration
│
├── docs/
│   ├── design/
│   │   ├── SuperRun_Game_Design_Document_v1.0.docx
│   │   └── SuperRun_Game_Design_Document_v1.0.pdf
│   ├── planning/
│   │   ├── SuperRun_4_Member_Development_Plan_v1.0.docx
│   │   └── DEVELOPMENT_PLAN.md
│   ├── architecture/
│   │   ├── CLASS_DIAGRAM.md               # Mermaid UML, editable on GitHub
│   │   └── class-diagram.mmd              # Diagram source
│   ├── environment/
│   │   └── ENVIRONMENT.md
│   └── decisions/
│       └── ADR-001-graphics-library.md
│
├── .github/
│   ├── ISSUE_TEMPLATE/
│   │   ├── task.md
│   │   └── bug_report.md
│   ├── PULL_REQUEST_TEMPLATE.md
│   ├── copilot-instructions.md
│   └── workflows/
│       └── build.yml
│
├── assets/
│   ├── backgrounds/                       # Member 3 – world backgrounds
│   ├── player/                            # Member 1 – player sprites/animations
│   ├── enemies/                            # Member 2 – enemy sprites
│   ├── objects/                            # Member 2 – platforms, coins, hazards, exit
│   ├── audio/                              # Member 4 – sounds/music
│   └── fonts/                              # Member 4 – UI fonts
│
├── src/
│   ├── main.cpp                            # Member 4
│   ├── core/
│   │   ├── Game.h / Game.cpp              # Member 4
│   │   ├── GameState.h                    # Member 4
│   │   ├── RunData.h                      # Member 4
│   │   ├── GameConfig.h                   # Member 4; values agreed by all
│   │   └── InputState.h                   # Member 4; shared input contract
│   ├── player/
│   │   ├── Player.h / Player.cpp          # Member 1
│   │   └── RunSpeedController.h / .cpp    # Member 1
│   ├── entities/
│   │   ├── GameObject.h / .cpp            # Member 2
│   │   ├── Platform.h / .cpp              # Member 2
│   │   ├── Enemy.h / .cpp                 # Member 2
│   │   ├── Coin.h / .cpp                  # Member 2
│   │   ├── Hazard.h / .cpp                # Member 2
│   │   ├── LowObstacle.h / .cpp           # Member 2
│   │   └── Exit.h / .cpp                  # Member 2
│   ├── systems/
│   │   ├── CollisionManager.h / .cpp      # Member 2
│   │   └── CollisionEvent.h               # Member 2; consumed by Member 4
│   ├── world/
│   │   ├── Level.h / .cpp                 # Member 3
│   │   ├── LevelManager.h / .cpp          # Member 3
│   │   ├── LevelData.h / .cpp             # Member 3
│   │   └── Background.h / .cpp             # Member 3
│   ├── ui/
│   │   └── UIManager.h / .cpp             # Member 4
│   └── audio/
│       └── AudioManager.h / .cpp          # Member 4
│
└── tests/                                 # All members test their own module
```

The source folders now contain the implemented Member 1-4 systems. `CMakeLists.txt` builds the complete game and five test executables. The per-member implementation summary and pull requests are tracked in [Project Status](docs/project/PROJECT_STATUS.md).

## 5. Environment requirements

See [docs/environment/ENVIRONMENT.md](docs/environment/ENVIRONMENT.md) for OS-specific notes. The agreed baseline is:

- C++17-capable compiler.
- CMake 3.28 or newer (the starter fetches SFML from source through CMake).
- Git.
- SFML **3.1.0**, pinned in `CMakeLists.txt`.
- Internet access on the first CMake configure so FetchContent can download SFML.
- VS Code is recommended but not mandatory. All four members must use the same SFML release and compatible project settings.

Do not mix SFML 2.x headers/examples with SFML 3.x code.

## 6. Build and run

### Windows (Visual Studio 2022 recommended)

Install Git, CMake 3.28+, and Visual Studio 2022 with the **Desktop development with C++** workload. From PowerShell in the repository root:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\bin\Debug\SuperRun.exe
```

### Ubuntu / Debian-based Linux

Install the compiler, CMake, Git and SFML build dependencies:

```bash
sudo apt update
sudo apt install -y build-essential git cmake libxrandr-dev libxcursor-dev \
  libxi-dev libudev-dev libfreetype-dev libflac-dev libvorbis-dev libopenal-dev libharfbuzz-dev \
  libgl1-mesa-dev libegl1-mesa-dev
```

Then configure, build and run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bin/SuperRun
```

### macOS

Install Xcode Command Line Tools, Git and CMake 3.28+. Then:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bin/SuperRun
```

The first configure downloads SFML 3.1.0. The first build can take longer than later builds. See the official [SFML CMake tutorial](https://www.sfml-dev.org/tutorials/3.1/getting-started/cmake/) if the dependency setup fails on your operating system.

**Integrated game status:** the application renders the player, platforms, coins, enemies, hazards, low obstacles, exits and three themed scrolling worlds. The French title screen opens an animated level selector, and original chiptune sound effects are synthesized by the audio manager at runtime. The visuals are procedural SFML shapes. A manual play-through is still useful for tuning game feel and difficulty.

## 7. How to play

The game opens in French. Choose **JOUER** (or press **Enter**) to open level selection. Pick a level with the mouse or left/right arrows, then click its card or press **Enter**. The world scrolls automatically; the player stays near the left side of the viewport.

| Key | Action |
|---|---|
| `Space` / `Up` | Jump (only while grounded) |
| `Down` / `S` | Slide under low obstacles |
| `Escape` / `P` | Pause or resume |
| `R` | Restart the current run |
| `M` | Return to the welcome screen |
| `Enter` | Open level selection, launch the chosen level, continue, resume, or retry |
| `Left` / `Right` | Choose a level on the selection screen |
| Mouse click | Choose a menu button or level card |

Collect coins for 10 points each, stomp enemies from above, avoid spikes and gaps, and reach each level exit. The run has three shared lives across all three levels. Jump, slide, coin, stomp, damage, menu and level-clear effects are synthesized at runtime; see [asset credits](assets/ASSET_CREDITS.md).

## 8. Team responsibilities

| Member | Main responsibility | Primary source folders |
|---|---|---|
| Member 1 | Player movement, jumping, sliding, automatic run speed, bounce, damage protection and respawn behaviour | `src/player/`, `assets/player/` |
| Member 2 | GameObject family, platforms, enemies, coins, hazards, low obstacles, exit and collision events | `src/entities/`, `src/systems/`, `assets/enemies/`, `assets/objects/` |
| Member 3 | Level layouts, scrolling world, backgrounds, level loading/reset and three themed environments | `src/world/`, `assets/backgrounds/` |
| Member 4 | Main loop, Game, states, RunData, input, UI, audio, CMake, README and final integration | `src/main.cpp`, `src/core/`, `src/ui/`, `src/audio/`, build/docs integration |

All members are responsible for tests, code review, fixing integration issues and keeping the shared build working. See the detailed [Development Plan](docs/planning/DEVELOPMENT_PLAN.md).

## 9. Team workflow

1. Pick or create a GitHub Issue for one concrete task.
2. Assign one owner and add the relevant member label and milestone.
3. Create a short-lived branch from the latest `main`, e.g. `feat/12-player-jump`.
4. Implement only the assigned work and keep commits small and descriptive.
5. Build and test locally.
6. Open a Pull Request, link the Issue with `Closes #<number>`, and complete the PR template.
7. Ask another member for review. Do not merge code that breaks the build.
8. Merge into `main` only after the review and build check pass.

Suggested milestones: `M0 Team Setup`, `M1 Module Stubs`, `M2 First Playable Slice`, `M3 Three-Level Game`, `M4 Evaluation Freeze`.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before your first contribution.

## 10. AI-assisted development

AI tools are optional personal assistants, not the source of truth. Each member may use Claude, GitHub Copilot, ChatGPT or another assistant, but must:

- Give the assistant the relevant Issue and module ownership.
- Ask it to read `AGENTS.md` and the relevant project documents.
- Keep generated changes within the assigned module unless the team agrees otherwise.
- Review and understand all generated code before committing it.
- Compile and test the result; never report an unverified build as successful.
- Never paste passwords, access tokens, private keys or other secrets into an AI tool or the repository.

`AGENTS.md`, `CLAUDE.md` and `.github/copilot-instructions.md` repeat the same shared engineering rules for different assistants.

## 11. Asset and licensing rules

Use original assets, assets with an explicit license allowing the intended use, or simple placeholders created by the team. Record each external asset's source, creator and license in `assets/ASSET_CREDITS.md`. Do not commit unlicensed commercial sprites, music or fonts. Background landmarks are decorative only and must not create collision geometry.

## 12. Definition of done for v1.0

The project is ready for the evaluation demonstration when:

- The first screen explains objective, controls and core rules before starting.
- A fresh run begins with three lives, zero score and Level 1.
- The player automatically runs; the camera remains fixed and the world scrolls right-to-left.
- Speed increases smoothly and stops at a fair maximum.
- Jump works only while grounded; slide passes under designated low obstacles.
- A descending stomp defeats an enemy and bounces the player; side/underside contact damages the player.
- Hazards and falling below the level boundary cost one life.
- Respawn, protection, score, collected coin persistence and enemy reset follow the GDD.
- All three levels have their distinct country/landmark backgrounds and exits.
- Level Complete, Continue, Pause, Game Over and Victory flows work correctly.
- The project builds from a clean checkout using the README instructions.

---

**SuperRun Team — GDD v1.0 baseline.** Keep this README and the documents in `docs/` aligned whenever the team formally approves a design or technical change.

