#pragma once
#include <SDL.h>
#include "Player.h"
#include "Level.h"
#include "WorldSettings.h"

class Game {
    
public:
    Game(SDL_Renderer* renderer, const LevelDefinition& def);
    void run();
    bool jumpOccured(SDL_Event event);

private:
    void handleEvents();
    void update(float dt);
    void checkCollisions();
    void render();

    SDL_Renderer* renderer;
    bool running;
    Uint32 lastTick;

    WorldSettings world;
    Player player;
    Level level;

    bool jumpBuffered;
    float jumpBufferTime;
};