cmake_minimum_required(VERSION 3.30)
project(game)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)

include_directories(
        ${CMAKE_SOURCE_DIR}/tiles
        ${CMAKE_SOURCE_DIR}/entities
        ${CMAKE_SOURCE_DIR}/objects
)

FetchContent_MakeAvailable(SFML)

add_executable(game main.cpp
        tiles/Tile.cpp
        tiles/Tile.h
        tiles/GrassTile.cpp
        tiles/GrassTile.h
        tiles/WaterTile.cpp
        tiles/WaterTile.h
        tiles/TileFactory.cpp
        tiles/TileFactory.h
        entities/Player.cpp
        entities/Player.h
        tiles/WallTile.cpp
        tiles/WallTile.h
        tiles/PlayerStartTile.cpp
        tiles/PlayerStartTile.h
        tiles/FinishTile.cpp
        tiles/FinishTile.h
        objects/Bullet.cpp
        objects/Bullet.h
        entities/Enemy.cpp
        entities/Enemy.h
        entities/WalkerEnemy.cpp
        entities/WalkerEnemy.h
        tiles/BuffTile.cpp
        tiles/BuffTile.h
        tiles/EnemyTile.cpp
        tiles/EnemyTile.h
        entities/GhostWalkerEnemy.cpp
        entities/GhostWalkerEnemy.h
        entities/EnemySpawner.cpp
        entities/EnemySpawner.h
        tiles/SuperBuffTile.cpp
        tiles/SuperBuffTile.h
        tiles/TreeTile.cpp
        tiles/TreeTile.h
        tiles/SuperWallTile.cpp
        tiles/SuperWallTile.h
        entities/EliteGhostWalkerEnemy.cpp
        entities/EliteGhostWalkerEnemy.h
        entities/EliteWalkerEnemy.cpp
        entities/EliteWalkerEnemy.h
)

add_custom_command(TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:game>/assets)

target_link_libraries(game PRIVATE SFML::Graphics)
