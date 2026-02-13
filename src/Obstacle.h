#pragma once
#include <SDL.h>
#include "WorldSettings.h"

enum class ObstacleType{
    Floor,
    Solid,
    Lethal,
    Trigger,
    Finish
};

class Obstacle {
public:
    Obstacle(float x, float y, int w, int h, ObstacleType type);

    void update(float dt, const WorldSettings& world);
    void render(SDL_Renderer* renderer) const;
    void reset();
    bool isOffScreen() const;

    SDL_Rect getBounds() const;
    ObstacleType getType() const;

    float getX() const;
    float getWidth() const;

    void setX(float x);

private:
    float x, y;
    float startX, startY;
    int width, height;
    ObstacleType type;
};
