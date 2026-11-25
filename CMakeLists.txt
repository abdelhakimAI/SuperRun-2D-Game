cmake_minimum_required(VERSION 3.28)
project(SuperRun LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# Pin SFML to one version so all four team members use the same API.
# CMake downloads this exact version on the first configure.
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

# Add each module's .cpp files here as the team implements and merges them.
set(SUPERRUN_SOURCES
    src/main.cpp
)

add_executable(SuperRun ${SUPERRUN_SOURCES})
target_compile_features(SuperRun PRIVATE cxx_std_17)
target_link_libraries(SuperRun PRIVATE SFML::Graphics)

# When Member 4 integrates AudioManager, add SFML::Audio to the link list.

if(MSVC)
    target_compile_options(SuperRun PRIVATE /W4)
else()
    target_compile_options(SuperRun PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT SuperRun)
