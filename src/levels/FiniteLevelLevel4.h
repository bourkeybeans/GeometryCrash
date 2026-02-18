#pragma once

#include "Common.h"
#include "../LevelTools.h"

inline LevelDefinition FiniteLevel_Level4()
{
    LevelDefinition level{};
    level.type = LevelType::Finite;

    constexpr float FLOOR_Y = 400.0f;
    constexpr float GRID = 40.0f;
    constexpr int FLOOR_WIDTH = 400;
    constexpr int TILES = 38;

    level.length = TILES * FLOOR_WIDTH;

    LevelTools::floor(level, TILES);

    float x = 700.0f;

    constexpr int INTRO_STEPS = 5;
    constexpr float INTRO_SPACING = 2.0f;
    constexpr float INTRO_RUN = (INTRO_STEPS - 1) * INTRO_SPACING * GRID + GRID;
    float introLethalStart = x - 120.0f;

    LevelTools::staircase(level, x, INTRO_STEPS, INTRO_SPACING, false);
    x += INTRO_RUN;

    LevelTools::block(level, x, FLOOR_Y - GRID * 6, GRID * 3, GRID);
    x += 180.0f;
    LevelTools::block(level, x, FLOOR_Y - GRID * 5, GRID * 3, GRID);
    x += 180.0f;
    LevelTools::block(level, x, FLOOR_Y - GRID * 6, GRID * 3, GRID);
    x += 210.0f;

    LevelTools::staircase(level, x, INTRO_STEPS, INTRO_SPACING, true);
    x += INTRO_RUN + 160.0f;

    LevelTools::floorDeathStrip(level, introLethalStart, x - introLethalStart - 200);

    x += 400;

    LevelTools::addTriple(level, x);
    x += 560.0f;

    LevelTools::spike(level, x + 2 * GRID);
    x += 240.0f;

    LevelTools::spike(level, x);
    x += 400;

    constexpr int MID_STEPS = 7;
    constexpr float MID_SPACING = 1.35f;
    constexpr float MID_RUN = (MID_STEPS - 1) * MID_SPACING * GRID + GRID;
    float midLethalStart = x - 100.0f;

    LevelTools::staircase(level, x, MID_STEPS, MID_SPACING, false);
    x += MID_RUN + 90.0f;
    LevelTools::staircase(level, x, MID_STEPS, MID_SPACING, true);
    x += MID_RUN + 170.0f;

    LevelTools::floorDeathStrip(level, midLethalStart, x - midLethalStart);

    x += 120;
    LevelTools::portalGate(level, x, PortalType::Ship);
    x += 650.0f;

    LevelTools::flySection(level, x, 13 * GRID, 170.0f);
    x += 14 * GRID + 240.0f;

    LevelTools::ufoCorridor(level, x, 8, GRID * 3.2f, 130.0f, 155.0f, 1);
    x += 8 * GRID * 3.2f + 320.0f;
    LevelTools::flySection(level, x, 12 * GRID, 100.0f);
    x += 12 * GRID + 240.0f;

    LevelTools::ufoCorridor(level, x, 8, GRID * 3.2f, 110.0f, 115.0f, 1);
    x += 8 * GRID * 3.2f + 320.0f;

    LevelTools::portalGate(level, x, PortalType::Cube);
    x += 380.0f;

    constexpr int RETURN_STEPS = 6;
    constexpr float RETURN_SPACING = 1.5f;
    constexpr float RETURN_RUN = (RETURN_STEPS - 1) * RETURN_SPACING * GRID + GRID;
    float returnLethalStart = x - 80.0f;

    LevelTools::staircase(level, x, RETURN_STEPS, RETURN_SPACING, false);
    x += RETURN_RUN + 70.0f;

    for (int i = 0; i < 4; i++)
    {
        float h = (i % 2 == 0) ? 6.0f : 5.0f;
        LevelTools::block(level, x, FLOOR_Y - GRID * h, GRID * 2, GRID);
        x += 160.0f;
    }

    x += 90.0f;
    LevelTools::staircase(level, x, RETURN_STEPS, RETURN_SPACING, true);
    x += RETURN_RUN + 170.0f;

    LevelTools::floorDeathStrip(level, returnLethalStart, x - returnLethalStart - 300);

    LevelTools::portalGate(level, x, PortalType::UFO);
    x += 500.0f;

    LevelTools::ufoCorridor(level, x, 10, GRID * 2.8f, 135.0f, 140.0f, 1);
    x += 10 * GRID * 2.8f + 360.0f;

    LevelTools::portalGate(level, x, PortalType::Cube);
    x += 320.0f;

    LevelTools::addTriple(level, x);
    x += 340.0f;

    constexpr int FINAL_RAMP_STEPS = 4;
    constexpr float FINAL_RAMP_SPACING = 1.3f;
    constexpr float FINAL_RAMP_RUN =
        (FINAL_RAMP_STEPS - 1) * FINAL_RAMP_SPACING * GRID + GRID;
    LevelTools::staircase(level, x, FINAL_RAMP_STEPS, FINAL_RAMP_SPACING, false);
    x += FINAL_RAMP_RUN + 250.0f;


    LevelTools::portalGate(level, x, PortalType::Ship);
    x += 260.0f;

    float finalFlyLethalStart = x - 80.0f;
    constexpr int FINAL_DODGE_COLUMNS = 15;
    constexpr float FINAL_DODGE_SPACING = 120.0f;
    constexpr float FINAL_DODGE_SIZE = 28.0f;
    float finalFlyWidth = FINAL_DODGE_COLUMNS * FINAL_DODGE_SPACING + 260.0f;

    LevelTools::lethalRect(level, finalFlyLethalStart, 0.0f, finalFlyWidth, 70.0f);
    LevelTools::lethalRect(level, finalFlyLethalStart, FLOOR_Y, finalFlyWidth, 200.0f);

    constexpr float FINAL_CUBE_Y[6] = { 90.0f, 130.0f, 170.0f, 215.0f, 260.0f, 315.0f };
    for (int i = 0; i < FINAL_DODGE_COLUMNS; i++)
    {
        float cx = x + i * FINAL_DODGE_SPACING;
        int lane = (i * 2) % 6;
        LevelTools::lethalRect(level, cx, FINAL_CUBE_Y[lane], FINAL_DODGE_SIZE, FINAL_DODGE_SIZE);

        if (i % 2 == 1)
        {
            int secondLane = (lane + 3) % 6;
            LevelTools::lethalRect(level, cx + 56.0f, FINAL_CUBE_Y[secondLane], FINAL_DODGE_SIZE, FINAL_DODGE_SIZE);
        }

        // Regularly block the low "straight line" route.
        if (i % 3 == 0)
        {
            LevelTools::lethalRect(level, cx + 28.0f, 325.0f, FINAL_DODGE_SIZE, FINAL_DODGE_SIZE);
        }
    }

    x += finalFlyWidth;

    LevelTools::portalGate(level, x, PortalType::Cube);
    x += 260.0f;

    LevelTools::finish(level, x);

    return level;
}
