#pragma once
#include <vector>
#include "Obstacle.h" 
#include "Portal.h"
enum class LevelType {
    Loop, // looping levels
    Finite
};


struct ObstacleDef {
    float x;
    float y;
    int w;
    int h;
    ObstacleType type;
};

struct PortalDef {
    float x;
    float y;
    PortalType type;
};

struct LevelDefinition {
    LevelType type;
    float length;
    std::vector<ObstacleDef> obstacles;
    std::vector<PortalDef> portals;
};
