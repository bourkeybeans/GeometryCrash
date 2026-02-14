#pragma once

#include "../LevelDefinition.h"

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

inline void addBlock(LevelDefinition& level, float x, float y, int w = 40, int h = 40)
{
    level.obstacles.push_back({
        x,
        y,
        w,
        h,
        ObstacleType::Solid
    });
}

inline void addStaircase(LevelDefinition& level, float startX, int steps)
{
    constexpr float GRID = 40.0f;
    constexpr float FLOOR_TOP = 400.0f;

    for (int i = 0; i < steps; i++)
    {
        addBlock(
            level,
            startX + i * GRID,
            FLOOR_TOP - GRID * (i + 1)
        );
    }
}

inline void addFloorTile(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        400.0f,
        400,
        200,
        ObstacleType::Floor
    });
}

inline void addFloor(LevelDefinition& level, int tileCount, float startX = 0.0f)
{
    constexpr int FLOOR_WIDTH = 400;
    for (int i = 0; i < tileCount; i++)
        addFloorTile(level, startX + i * FLOOR_WIDTH);
}

inline void addSpike(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        360.0f,
        40,
        40,
        ObstacleType::Solid
    });
}

inline void addFinish(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        200.0f,
        20,
        300,
        ObstacleType::Finish
    });
}

inline void addPortal(LevelDefinition& level, float x, PortalType t)
{
    level.portals.push_back({
        x,
        320.0f,
        t
    });
}

inline void addSoftTriple(LevelDefinition& level, float x)
{
    constexpr float GRID = 40.0f;

    addSpike(level, x);
    addSpike(level, x + GRID);
    addSpike(level, x + 3 * GRID);
}
