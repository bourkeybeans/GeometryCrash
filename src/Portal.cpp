#include "Portal.h"


Portal::Portal(float x, float y, PortalType type)
    : x(x),
      y(y),
      startX(x),
      startY(y),    
      type(type),
      active(true)
{}

SDL_Rect Portal::getBounds() const
{
    return SDL_Rect{
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(WIDTH),
        static_cast<int>(HEIGHT)
    };
}

void Portal::update(float dt, const WorldSettings& world){
     x -= world.scrollSpeed * dt;
}

void Portal::render(SDL_Renderer* renderer) const
{
    SDL_Rect rect = getBounds();

    switch (type)
    {
        case PortalType::Ship:
            // Pink
            SDL_SetRenderDrawColor(renderer, 255, 105, 180, 255);
            break;

        case PortalType::UFO:
            // Orange
            SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255);
            break;

        default:
            // Fallback (blue)
            SDL_SetRenderDrawColor(renderer, 50, 200, 255, 255);
            break;
    }

    SDL_RenderFillRect(renderer, &rect);
}



PortalType Portal::getType() const
{
    return type;
}

bool Portal::isActive() const
{
    return active;
}

void Portal::activate(){
    this->active = true;
}

void Portal::deactivate()
{
    this->active = false;
}

void Portal::reset()
{
    x = this->startX;
    y = this->startY;
    active = true;
}


bool Portal::isOffScreen() const
{
    return x + WIDTH < 0;
}

float Portal::getX() const
{
    return x;
}

void Portal::setX(float newX)
{
    x = newX;
}

