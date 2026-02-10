#pragma once
#include "LevelDefinition.h"

inline void addStandardFloor(
    LevelDefinition& level,
    int tileCount,
    float startX = 0.0f
)
{
    constexpr float FLOOR_Y = 400.0f;
    constexpr int FLOOR_HEIGHT = 200;
    constexpr int FLOOR_WIDTH = 400;

    for (int i = 0; i < tileCount; i++)
    {
        level.obstacles.push_back({
            startX + i * FLOOR_WIDTH,
            FLOOR_Y,
            FLOOR_WIDTH,
            FLOOR_HEIGHT,
            ObstacleType::Floor
        });
    }
}

inline LevelDefinition EndlessLevel1()
{
    LevelDefinition level;
    level.type = LevelType::Loop;

    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILE_COUNT  = 6; // enough room for content

    level.length = TILE_COUNT * FLOOR_WIDTH;

    addStandardFloor(level, TILE_COUNT);

    level.obstacles.push_back({
        600.0f,
        360.0f,
        40,
        40,
        ObstacleType::Lethal
    });

    level.portals.push_back({
        1000.0f,
        320.0f,
        PortalType::UFO
    });

    level.portals.push_back({
        1600.0f,
        320.0f,
        PortalType::Ship
    });

    return level;
}
