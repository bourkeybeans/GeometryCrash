#pragma once
#include "LevelDefinition.h"

class LevelTools
{
public:
    static void floor(LevelDefinition& level, int tiles, float startX = 0.0f);
    static void ceiling(LevelDefinition& level, int tiles, float startX = 0.0f);
    static void spike(LevelDefinition& level, float x);
    static void block(LevelDefinition& level, float x, float y, int w = 40, int h = 40);
    static void finish(LevelDefinition& level, float x);
    static void portal(LevelDefinition& level, float x, PortalType type);
    static void ceilingBlock(LevelDefinition& level, float x, int height);
    static void ufoCorridor(
    LevelDefinition& level,
    float startX,
    int segments,
    float spacing,
    float gapY,
    float gapH,
    int thicknessBlocks
);
    static void staircase(
        LevelDefinition& level,
        float startX,
        int steps,
        float spacing = 2.0f,
        bool flip = false
    );
    static void addTriple(LevelDefinition& level, float x);
    static void lethalRect(LevelDefinition& level, float x, float y, float w, float h);

    static void portalGate(LevelDefinition& level, float x, PortalType type);

    static void flySection(
    LevelDefinition& level,
    float startX,
    float length,
    float gapHeight
    );

    static void floorDeathStrip(
    LevelDefinition& level,
    float startX,
    float width,
    float height = 40.0f
);

static void staircaseWithFloorTrap(
    LevelDefinition& level,
    float startX,
    int steps,
    float spacing
);

};
