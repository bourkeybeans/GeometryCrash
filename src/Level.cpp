#include "Level.h"


Level::Level(const LevelDefinition& def)
    : type(def.type),
      length(def.length)
{
    for (const auto& o : def.obstacles)
    {
        obstacles.emplace_back(
            o.x,
            o.y,
            o.w,
            o.h,
            o.type
        );
    }
    for (const auto& p : def.portals)
    {
        portals.emplace_back(
            p.x,
            p.y,
            p.type
        );
    }

}


void Level::update(float dt, const WorldSettings& world)
{
    for (auto& o : obstacles)
    {
        o.update(dt, world);

        // Floor ALWAYS loops
        if (o.getType() == ObstacleType::Floor && o.isOffScreen())
        {
            o.setX(o.getX() + length);
        }

        // Other obstacles only loop in loop levels (optional)
        if (type == LevelType::Loop &&
            o.getType() != ObstacleType::Floor &&
            o.isOffScreen())
        {
            o.setX(o.getX() + length);
        }
    }

            for (auto& p : portals)
        {
            p.update(dt, world);

            if (type == LevelType::Loop && p.isOffScreen())
            {
                p.setX(p.getX() + length);
            }
        }
}


void Level::render(SDL_Renderer* renderer) const
{
    for (const auto& obstacle : obstacles)
    {
        obstacle.render(renderer);
    }

    for (const auto& portal : portals){
        portal.render(renderer);
    }
}

const std::vector<Obstacle>& Level::getObstacles() const
{
    return obstacles;
}

void Level::reset()
{
    for (auto& obstacle : obstacles)
    {
        obstacle.reset();
    }
    for (auto& portal : portals)
    {
        portal.reset();
    }
    completed = false;

}

const std::vector<Portal>& Level::getPortals() const
{
    return portals;
}

std::vector<Portal>& Level::getPortals()
{
    return portals;
}

void Level::setComplete(){
    this->completed = true;
}

bool Level::isComplete() const{
    return this->completed;
}
