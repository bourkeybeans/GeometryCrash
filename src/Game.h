#pragma once
#include <SDL.h>
#include "Player.h"
#include "Level.h"
#include "WorldSettings.h"

enum class GameState
{
    Playing,
    LevelComplete
};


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
    void restartLevel();

    SDL_Renderer* renderer;
    bool running;
    Uint32 lastTick;

    WorldSettings world;
    Player player;
    GameState state = GameState::Playing;
    Level level;

};