#pragma once

#include "Common.h"

inline LevelDefinition EndlessLevel1()
{
    LevelDefinition level;
    level.type = LevelType::Loop;

    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILE_COUNT = 6;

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
