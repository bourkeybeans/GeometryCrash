#pragma once
#include <vector>
#include "Obstacle.h"
#include "WorldSettings.h"
#include "LevelDefinition.h"


class Level {
public:
    Level(const LevelDefinition& def);

    void update(float dt, const WorldSettings& world);
    void render(SDL_Renderer* renderer) const;
    void reset();
    void setComplete();
    bool isComplete() const;


    const std::vector<Obstacle>& getObstacles() const;
    const std::vector<Portal>& getPortals() const;
    std::vector<Portal>& getPortals();

private:
    LevelType type;
    float length; // how wide the level is
    std::vector<Obstacle> floorTiles;
    std::vector<Obstacle> obstacles;
    std::vector<Portal> portals;
    bool completed = false; 
    
};
