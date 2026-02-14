#pragma once

#include "Common.h"
#include "../LevelTools.h"

inline LevelDefinition FiniteLevel_Level3()
{
    LevelDefinition level{};
    level.type = LevelType::Finite;

    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILES = 32;
    constexpr float GRID = 40.0f;

    level.length = TILES * FLOOR_WIDTH;

    LevelTools::floor(level, TILES);

    float x = 800.0f;

    LevelTools::staircase(level, x, 3, 5.0f);
    LevelTools::floorDeathStrip(level, x - 100, 700.0f);

    x += 850;

    LevelTools::addTriple(level, x);
    LevelTools::spike(level, x);
    x += 900;

    LevelTools::spike(level, x);
    LevelTools::spike(level, x + 2 * GRID);
    x += 400;

    constexpr int STAIR_STEPS = 5;
    constexpr float STAIR_SPACING = 2.0f;
    constexpr float STAIR_RUN = (STAIR_STEPS - 1) * STAIR_SPACING * GRID + GRID;

    LevelTools::staircase(level, x, STAIR_STEPS, STAIR_SPACING, false);
    x += STAIR_RUN + 120.0f;
    LevelTools::staircase(level, x, STAIR_STEPS, STAIR_SPACING, true);
    x += STAIR_RUN + 400.0f;

    LevelTools::addTriple(level, x);
    x += 900;

    for (int i = 0; i < 5; i++)
    {
        LevelTools::spike(level, x + i * 6 * GRID);
    }

    x += 1300;

    LevelTools::portal(level, x, PortalType::Ship);
    x += 800;

    float flyLength = 25 * GRID;
    float flyGap = 120.0f;

    LevelTools::flySection(level, x, flyLength, flyGap);

    x += flyLength + 600;

    LevelTools::portal(level, x, PortalType::UFO);
    x += 500;

    int segments = 10;
    float spacing = 4 * GRID;
    float gapY = 140.0f;
    float gapH = 150.0f;
    int thickness = 1;

    LevelTools::ufoCorridor(level, x, segments, spacing, gapY, gapH, thickness);

    x += segments * spacing + 500;

    LevelTools::portal(level, x, PortalType::Cube);
    x += 400;

    LevelTools::finish(level, level.length - 150);

    return level;
}
