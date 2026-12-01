# SuperRun – Environment and Build Requirements

## Approved development baseline

| Component | Version / requirement | Notes |
|---|---|---|
| Language | C++17 | Required by SFML 3. |
| Graphics / multimedia | SFML 3.1.0 | Exact version pinned in `CMakeLists.txt`. Do not mix SFML 2.x APIs. |
| Build system | CMake 3.28+ | The project fetches and builds SFML from source. |
| Version control | Git | Required for repository work and CMake FetchContent. |
| IDE/editor | VS Code recommended; Visual Studio, CLion or another CMake-capable IDE also acceptable | Editor choice is personal; compiler/library versions must remain compatible. |
| OS | Windows, Linux or macOS supported by SFML | Team should confirm that each member can configure and build. |

SFML's official documentation lists C++17 and minimum compiler versions of MSVC 16 (Visual Studio 2019), GCC 9, Clang 9 and AppleClang 12. When using prebuilt SFML packages, the compiler must match the package exactly. This repository uses CMake FetchContent to build the pinned SFML source version, rather than asking members to link arbitrary prebuilt binaries.

Official references:

- [SFML 3.1.0 download page](https://www.sfml-dev.org/download/sfml/3.1.0/)
- [SFML – Getting and Using SFML](https://www.sfml-dev.org/faq/build-use/)
- [SFML – CMake project template/tutorial](https://www.sfml-dev.org/tutorials/3.1/getting-started/cmake/)

## Recommended installations

### Windows

- Git for Windows.
- CMake 3.28 or newer.
- Visual Studio 2022 with **Desktop development with C++** (recommended) or another C++17-capable toolchain.
- VS Code (optional) with Microsoft C/C++ and CMake Tools extensions.

Do not download an arbitrary SFML binary and mix it with another compiler. The root CMake project fetches the pinned source dependency.

### Ubuntu / Debian Linux

Install build tools and SFML's documented native dependencies:

```bash
sudo apt update
sudo apt install -y build-essential git cmake libxrandr-dev libxcursor-dev \
  libxi-dev libudev-dev libfreetype-dev libflac-dev libvorbis-dev libopenal-dev libharfbuzz-dev \
  libgl1-mesa-dev libegl1-mesa-dev
```

Use a compiler with C++17 support (GCC 9+ or Clang 9+). Ensure CMake is 3.28 or newer; some distribution package repositories may provide an older version.

### macOS

- Xcode Command Line Tools.
- Git.
- CMake 3.28 or newer.
- A supported AppleClang toolchain (AppleClang 12+).

## VS Code extensions (optional, recommended)

- Microsoft C/C++ (`ms-vscode.cpptools`).
- CMake Tools (`ms-vscode.cmake-tools`).
- GitHub Pull Requests (`GitHub.vscode-pull-request-github`) if members prefer reviewing PRs from the editor.
- A single preferred AI coding extension per member, if desired. AI assistance is optional and all generated changes must be reviewed and tested.

## Configure and build

Run these commands from the repository root. The first configure downloads SFML 3.1.0 through CMake FetchContent, so internet access is required at least once.

### Windows – Visual Studio 2022 generator

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
.\build\bin\Debug\SuperRun.exe
```

### Linux / macOS – default generator

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bin/SuperRun
```

## Integrated build status

All four modules are implemented and registered in `CMakeLists.txt`. The game builds as one SFML 3.1.0 C++17 executable. CTest currently defines five targets: `RunDataTests`, `PlayerTests`, `CollisionTests`, `LevelTests` and `GameFlowTests`. The latest integrated GitHub Actions run passed configure, build and tests on Ubuntu, Windows and macOS. The target links `SFML::Graphics` and `SFML::Audio`; sound effects are optional and skipped safely when no files exist in `assets/audio/`. The current characters, objects and landmarks are procedural shapes rather than imported sprite assets. A manual play-through on a desktop remains necessary for final game-feel and balance review.

## Team environment rule

Before parallel development begins, every member must:

1. Install the agreed C++ compiler and CMake version.
2. Clone the same repository commit.
3. Run the configure and build commands successfully.
4. Confirm the same window size and C++ standard.
5. Report OS, compiler version and CMake version in the team setup Issue.

If one member cannot build the starter, resolve the environment mismatch before splitting implementation work further.
