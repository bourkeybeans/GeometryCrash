#pragma once

#include "Common.h"

inline LevelDefinition FiniteLevel_Basic1()
{
    LevelDefinition level{};
    level.type = LevelType::Finite;

    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILES = 12;
    level.length = TILES * FLOOR_WIDTH;

    addFloor(level, TILES);

    addSpike(level, 700.0f);
    addSpike(level, 1100.0f);
    addPortal(level, 1500.0f, PortalType::UFO);
    addFinish(level, level.length - 150);

    return level;
}
