#include "Obstacle.h"
#include "WorldSettings.h"

Obstacle::Obstacle(float x, float y, int w, int h, ObstacleType type)
    : x(x), y(y),
      startX(x), startY(y),
      width(w), height(h),
      type(type)
{}

void Obstacle::update(float dt, const WorldSettings& world)
{
    x -= world.scrollSpeed * dt;
}

void Obstacle::render(SDL_Renderer* renderer) const
{
    SDL_Rect rect{
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };

    switch (type)
    {
        case ObstacleType::Floor:
            SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            break;

        case ObstacleType::Solid:
            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
            break;

        case ObstacleType::Lethal:
            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
            break;

        case ObstacleType::Trigger:
            SDL_SetRenderDrawColor(renderer, 50, 200, 255, 255);
            break;

        case ObstacleType::Finish:
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            break;

        default:
            // Safety: if enum ever gets corrupted / mismatched, don't crash or draw random
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            break;
    }

    SDL_RenderFillRect(renderer, &rect);
}

SDL_Rect Obstacle::getBounds() const
{
    return SDL_Rect{
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };
}

ObstacleType Obstacle::getType() const
{
    return type;
}

void Obstacle::reset()
{
    x = startX;
    y = startY;
}

bool Obstacle::isOffScreen() const
{
    return x + width < 0;  
}

float Obstacle::getX() const
{
    return x;
}

float Obstacle::getWidth() const
{
    return width;
}
void Obstacle::setX(float x){
    this->x = x;
}