cmake_minimum_required(VERSION 3.28)
project(SuperRun LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Pin SFML to one version so all four team members use the same API.
# SuperRun is offline; disable the unused Network module and its TLS dependencies.
set(SFML_BUILD_NETWORK OFF CACHE BOOL "Disable unused SFML Network module" FORCE)
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

set(SUPERRUN_MODULE_SOURCES
    src/core/Game.cpp
    src/ui/UIManager.cpp
    src/audio/AudioManager.cpp
    src/player/Player.cpp
    src/player/RunSpeedController.cpp
    src/entities/GameObject.cpp
    src/entities/Platform.cpp
    src/entities/Enemy.cpp
    src/entities/Coin.cpp
    src/entities/Hazard.cpp
    src/entities/LowObstacle.cpp
    src/entities/Exit.cpp
    src/systems/CollisionManager.cpp
    src/world/Background.cpp
    src/world/Visuals.cpp
    src/world/Level.cpp
    src/world/LevelData.cpp
    src/world/LevelManager.cpp
)

add_executable(SuperRun src/main.cpp ${SUPERRUN_MODULE_SOURCES})
target_compile_features(SuperRun PRIVATE cxx_std_17)
target_link_libraries(SuperRun PRIVATE SFML::Graphics SFML::Audio)
add_custom_command(TARGET SuperRun POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/assets ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets
    COMMENT "Copying SuperRun assets beside the game executable"
)

if(MSVC)
    target_compile_options(SuperRun PRIVATE /W4)
else()
    target_compile_options(SuperRun PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT SuperRun)
set_property(TARGET SuperRun PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

include(CTest)
if(BUILD_TESTING)
    add_executable(SuperRunRunDataTests tests/RunDataTests.cpp)
    target_include_directories(SuperRunRunDataTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_features(SuperRunRunDataTests PRIVATE cxx_std_17)
    if(MSVC)
        target_compile_options(SuperRunRunDataTests PRIVATE /W4)
    else()
        target_compile_options(SuperRunRunDataTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME RunDataTests COMMAND SuperRunRunDataTests)

    add_executable(SuperRunPlayerTests
        tests/PlayerTests.cpp
        src/player/Player.cpp
        src/player/RunSpeedController.cpp
    )
    target_include_directories(SuperRunPlayerTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_features(SuperRunPlayerTests PRIVATE cxx_std_17)
    target_link_libraries(SuperRunPlayerTests PRIVATE SFML::Graphics)
    if(MSVC)
        target_compile_options(SuperRunPlayerTests PRIVATE /W4)
    else()
        target_compile_options(SuperRunPlayerTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME PlayerTests COMMAND SuperRunPlayerTests)

    add_executable(SuperRunCollisionTests
        tests/CollisionTests.cpp
        src/player/Player.cpp
        src/entities/GameObject.cpp
        src/entities/Platform.cpp
        src/entities/Enemy.cpp
        src/entities/Coin.cpp
        src/entities/Hazard.cpp
        src/entities/LowObstacle.cpp
        src/entities/Exit.cpp
        src/systems/CollisionManager.cpp
    )
    target_include_directories(SuperRunCollisionTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_features(SuperRunCollisionTests PRIVATE cxx_std_17)
    target_link_libraries(SuperRunCollisionTests PRIVATE SFML::Graphics)
    if(MSVC)
        target_compile_options(SuperRunCollisionTests PRIVATE /W4)
    else()
        target_compile_options(SuperRunCollisionTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME CollisionTests COMMAND SuperRunCollisionTests)

    add_executable(SuperRunLevelTests
        tests/LevelTests.cpp
        src/world/Background.cpp
        src/world/Visuals.cpp
        src/world/Level.cpp
        src/world/LevelData.cpp
        src/world/LevelManager.cpp
        src/entities/GameObject.cpp
        src/entities/Platform.cpp
        src/entities/Enemy.cpp
        src/entities/Coin.cpp
        src/entities/Hazard.cpp
        src/entities/LowObstacle.cpp
        src/entities/Exit.cpp
    )
    target_include_directories(SuperRunLevelTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_features(SuperRunLevelTests PRIVATE cxx_std_17)
    target_link_libraries(SuperRunLevelTests PRIVATE SFML::Graphics)
    if(MSVC)
        target_compile_options(SuperRunLevelTests PRIVATE /W4)
    else()
        target_compile_options(SuperRunLevelTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME LevelTests COMMAND SuperRunLevelTests)

    add_executable(SuperRunGameFlowTests
        tests/GameFlowTests.cpp
        ${SUPERRUN_MODULE_SOURCES}
    )
    target_include_directories(SuperRunGameFlowTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_features(SuperRunGameFlowTests PRIVATE cxx_std_17)
    target_link_libraries(SuperRunGameFlowTests PRIVATE SFML::Graphics SFML::Audio)
    if(MSVC)
        target_compile_options(SuperRunGameFlowTests PRIVATE /W4)
    else()
        target_compile_options(SuperRunGameFlowTests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME GameFlowTests COMMAND SuperRunGameFlowTests)
endif()

