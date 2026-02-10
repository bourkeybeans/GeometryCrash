#pragma once
#include "WorldSettings.h"
#include <SDL.h>

enum class PortalType{
    Ship,
    Cube,
    Wave,
    Ball,
    UFO
};

class Portal {

    public:
    Portal(float x, float y, PortalType type);
    void update(float dt, const WorldSettings& world);
    void render(SDL_Renderer* renderer) const;
    void reset();
    SDL_Rect getBounds() const;
    PortalType getType() const;
    bool isActive() const;
    void deactivate();
    void activate();

    bool isOffScreen() const;
    float getX() const;
    void setX(float x);



    private:
    static constexpr float WIDTH  = 40.0f;
    static constexpr float HEIGHT = 80.0f;
    float x, y, width, height;
    float startX, startY;
    PortalType type;
    bool active;
};