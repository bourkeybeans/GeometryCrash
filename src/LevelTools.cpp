#include "LevelTools.h"

constexpr float FLOOR_Y = 400.0f;
constexpr float GRID = 30.0f;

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

void LevelTools::ceiling(LevelDefinition& level, int tiles, float startX)
{
    constexpr int CEILING_WIDTH = 400;
    constexpr int CEILING_HEIGHT = 200;
    constexpr int CEILING_Y = -200;

    for (int i = 0; i < tiles; i++)
    {
        level.obstacles.push_back({
            startX + i * CEILING_WIDTH,
            CEILING_Y,
            CEILING_WIDTH,
            CEILING_HEIGHT,
            ObstacleType::Solid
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
    constexpr float MAX_STEP_ADVANCE = 56.0f; // keeps stair jumps reachable with current cube physics

    for (int i = 0; i < steps; i++)
    {
        float stepAdvance = spacing * GRID;
        if (stepAdvance > MAX_STEP_ADVANCE)
            stepAdvance = MAX_STEP_ADVANCE;

        float x = startX + i * stepAdvance;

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
    constexpr float GRID = 15.0f;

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
    constexpr float CEILING_Y = 0.0f;
    constexpr float COLUMN_W = 52.0f;
    constexpr float COLUMN_SPACING = 86.0f;

    // Keep the tunnel playable while honoring the requested gap target.
    float tunnelH = gapHeight;
    if (tunnelH < 100.0f) tunnelH = 100.0f;
    if (tunnelH > 240.0f) tunnelH = 240.0f;

    float tunnelTop = (FLOOR_TOP - tunnelH) * 0.5f;
    float tunnelBottom = tunnelTop + tunnelH;
    float endX = startX + length;

    for (float x = startX; x < endX; x += (COLUMN_W + COLUMN_SPACING))
    {
        float w = COLUMN_W;
        if (x + w > endX) w = endX - x;
        if (w <= 0.0f) break;

        // Ceiling-connected red column.
        lethalRect(level, x, CEILING_Y, w, tunnelTop);
        // Floor-connected red column.
        lethalRect(level, x, tunnelBottom, w, FLOOR_TOP - tunnelBottom);
    }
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


void LevelTools::ceilingBlock(LevelDefinition& level, float x, int height)
{
    constexpr float CEILING_Y = 0.0f; // top of screen

    for (int i = 0; i < height; i++)
    {
        float y = CEILING_Y + i * GRID;
        LevelTools::block(level, x, y, (int)GRID, (int)GRID);
    }
}

void LevelTools::ufoCorridor(
    LevelDefinition& level,
    float startX,
    int segments,
    float spacing,
    float gapY,
    float gapH,
    int thicknessBlocks
)
{
    // gapY is the TOP of the safe gap
    // gapH is the height of the safe gap

    float ceilingY = 0.0f;
    float floorTop = FLOOR_Y;

    int pillarW = (int)(thicknessBlocks * GRID);

    for (int i = 0; i < segments; i++)
    {
        float x = startX + i * spacing;

        // alternate shifting the gap up/down a bit
        float dy = (i % 2 == 0) ? -GRID : +GRID;
        float thisGapY = gapY + dy;

        // clamp so gap stays between ceiling and floor
        if (thisGapY < GRID) thisGapY = GRID;
        if (thisGapY + gapH > floorTop - GRID) thisGapY = floorTop - GRID - gapH;

        // Top pillar: from ceiling down to gap
        lethalRect(level, x, ceilingY, pillarW, thisGapY);

        // Bottom pillar: from gap bottom down to floor
        float bottomY = thisGapY + gapH;
        lethalRect(level, x, bottomY, pillarW, floorTop - bottomY);
    }
}

void LevelTools::portalGate(LevelDefinition& level, float x, PortalType type)
{
    constexpr float PORTAL_WIDTH  = 40.0f;
    constexpr float PORTAL_HEIGHT = 80.0f;
    constexpr float GATE_WIDTH    = 40.0f;

    float portalTop = FLOOR_Y - PORTAL_HEIGHT;
    float portalBottom = FLOOR_Y;

    float gateLeft = x;

    // lethal ABOVE portal
    lethalRect(
        level,
        gateLeft,
        0.0f,
        GATE_WIDTH,
        portalTop
    );


    // place portal
    portal(level, x, type);
}

