#pragma once

#include "Common.h"

inline LevelDefinition FiniteLevel_Level2()
{
    LevelDefinition level{};
    level.type = LevelType::Finite;

    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILES = 28;
    constexpr float GRID = 25.0f;
    constexpr float FLOOR_TOP = 400.0f;

    level.length = TILES * FLOOR_WIDTH;

    addFloor(level, TILES);

    float x = 700.0f;

    addSpike(level, x);
    x += 500;

    addSpike(level, x);
    addSpike(level, x + 2 * GRID);
    x += 900;

    addSpike(level, x);
    addSpike(level, x + 2 * GRID);
    addSpike(level, x + 4 * GRID);
    x += 1200;

    addStaircase(level, x, 4);
    x += 4 * GRID + 400;

    x += 1200;
    x += 1000;

    for (int i = 0; i < 4; i++)
    {
        addSpike(level, x + i * 8 * GRID);
    }

    x += 1200;

    addPortal(level, x, PortalType::Ship);
    x += 800;

    for (int i = 0; i < 22; i++)
    {
        addBlock(
            level,
            x + i * GRID,
            FLOOR_TOP - 300.0f,
            40,
            40
        );
    }

    for (int i = 0; i < 22; i += 4)
    {
        addBlock(
            level,
            x + i * GRID,
            FLOOR_TOP - 40.0f,
            40,
            40
        );
    }

    x += 22 * GRID + 600;

    addPortal(level, x, PortalType::Cube);
    x += 800;

    addSpike(level, x);
    x += 400;
    addSpike(level, x + 8 * GRID);
    x += 600;

    addSoftTriple(level, x);
    x += 700;

    addSpike(level, x);
    addSpike(level, x + GRID);
    x += 600;

    addFinish(level, x);

    return level;
}
