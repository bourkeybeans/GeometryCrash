#include "LevelTools.h"

constexpr float FLOOR_Y = 400.0f;
constexpr float GRID = 40.0f;

void LevelTools::floor(LevelDefinition& level, int tiles, float startX)
{
    constexpr int FLOOR_WIDTH = 400;

    for (int i = 0; i < tiles; i++)
    {
        level.obstacles.push_back({
            startX + i * FLOOR_WIDTH,
            FLOOR_Y,
            FLOOR_WIDTH,
            200,
            ObstacleType::Floor
        });
    }
}

void LevelTools::spike(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        FLOOR_Y - 40,
        40,
        40,
        ObstacleType::Lethal
    });
}

void LevelTools::block(LevelDefinition& level, float x, float y, int w, int h)
{
    level.obstacles.push_back({
        x,
        y,
        w,
        h,
        ObstacleType::Solid
    });
}

void LevelTools::finish(LevelDefinition& level, float x)
{
    level.obstacles.push_back({
        x,
        FLOOR_Y - 300,
        20,
        300,
        ObstacleType::Finish
    });
}

void LevelTools::portal(LevelDefinition& level, float x, PortalType type)
{
    level.portals.push_back({
        x,
        FLOOR_Y - 80,
        type
    });
}

void LevelTools::staircase(
    LevelDefinition& level,
    float startX,
    int steps,
    float spacing,
    bool flip
)
{
    constexpr float GRID = 40.0f;
    constexpr float FLOOR_TOP = 400.0f;

    for (int i = 0; i < steps; i++)
    {
        float x = startX + i * spacing * GRID;

        int heightIndex = flip ? (steps - 1 - i) : i;

        // Stack blocks up to heightIndex
        for (int h = 0; h <= heightIndex; h++)
        {
            float y = FLOOR_TOP - GRID * (h + 1);
            block(level, x, y);
        }
    }
}




void LevelTools::addTriple(LevelDefinition& level, float x)
{
    constexpr float GRID = 40.0f;

    spike(level, x);
    spike(level, x + GRID);
    spike(level, x + 2 * GRID);
}


void LevelTools::lethalRect(LevelDefinition& level, float x, float y, float w, float h)
{
    level.obstacles.push_back({
        x,
        y,
        static_cast<int>(w),
        static_cast<int>(h),
        ObstacleType::Lethal
    });
}



void LevelTools::flySection(
    LevelDefinition& level,
    float startX,
    float length,
    float gapHeight
)
{
    constexpr float FLOOR_TOP = 400.0f;
    constexpr float BAND_HEIGHT = 80.0f;

    // Define top band position (fixed vertical placement)
    float ceilingY = FLOOR_TOP - 300.0f;

    // Top lethal band
    lethalRect(
        level,
        startX,
        ceilingY,
        length,
        BAND_HEIGHT
    );

    // Bottom lethal band
    lethalRect(
        level,
        startX,
        ceilingY + BAND_HEIGHT + gapHeight,
        length,
        BAND_HEIGHT
    );
}

void LevelTools::floorDeathStrip(
    LevelDefinition& level,
    float startX,
    float width,
    float height
)
{
    constexpr float FLOOR_TOP = 400.0f;

    lethalRect(
        level,
        startX,
        FLOOR_TOP,
        width,
        height
    );
}

