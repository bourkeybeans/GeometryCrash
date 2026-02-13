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

inline void addFloorTile(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        400.0f,   // FLOOR_Y
        400,      // FLOOR_WIDTH
        200,      // FLOOR_HEIGHT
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

inline void addFinish(LevelDefinition& level, float x){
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
    addSpike(level, x + 3 * GRID); // skip one tile
}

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

    // =========================
    // SECTION 1 – Clean Rhythm
    // =========================
    addSpike(level, x);
    x += 500;

    addSpike(level, x);
    addSpike(level, x + 2 * GRID);
    x += 900;

    addSpike(level, x);
    addSpike(level, x + 2 * GRID);
    addSpike(level, x + 4 * GRID);
    x += 1200;

    // =========================
    // SECTION 2 – Fair Staircase
    // =========================
    addStaircase(level, x, 4);
    x += 4 * GRID + 400;

    // Small breathing space
    x += 1200;

    // Soft triple (fair)
    x += 1000;

    // =========================
    // SECTION 3 – Ground Pressure
    // =========================
    for (int i = 0; i < 4; i++)
    {
        addSpike(level, x + i * 8 * GRID);
    }

    x += 1200;

    // =========================
    // SECTION 4 – Ship Portal
    // =========================
    addPortal(level, x, PortalType::Ship);
    x += 800;

    // =========================
    // SECTION 5 – Straight Fly (Balanced)
    // =========================

    // Ceiling (higher now = more forgiving)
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

    // Floor bumps (wider gaps)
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

    // =========================
    // SECTION 6 – Back To Cube
    // =========================
    addPortal(level, x, PortalType::Cube);
    x += 800;

    // =========================
    // FINAL SECTION – Fair But Tight
    // =========================
    addSpike(level, x);
    x += 400;
    addSpike(level, x + 8 * GRID);
    x += 600;

    addSoftTriple(level, x);
    x += 700;

    addSpike(level, x);
    addSpike(level, x + GRID);
    x += 600;

    // =========================
    // FINISH
    // =========================
    addFinish(level, level.length - 150);

    return level;
}
