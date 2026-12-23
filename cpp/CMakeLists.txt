cmake_minimum_required(VERSION 3.20)
project(tbs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(game
    src/main.cpp
    src/field.cpp
    src/baseUnit.cpp
    src/tower.cpp
    src/baseHero.cpp
    src/warrior.cpp
    src/archer.cpp
    src/mage.cpp
    src/squad.cpp
    src/healAbility.cpp
    src/freezeAbility.cpp
    src/snakeBiteAbility.cpp
    src/explosionAbility.cpp
    src/electricChargeAbility.cpp
    src/turnQueue.cpp
    src/position.cpp
    src/level.cpp
    src/levelLoader.cpp
    src/battle.cpp
    src/consoleView.cpp
)

target_include_directories(game PRIVATE include)
target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(game PRIVATE LEVELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/levels")