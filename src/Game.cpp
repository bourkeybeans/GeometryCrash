#include "Game.h"
#include <SDL.h>
#include "Level.h"

constexpr bool GODMODE = true;

Game::Game(SDL_Renderer* renderer, const LevelDefinition& def)
    : renderer(renderer),
      running(true),
      lastTick(SDL_GetTicks()),
      player(200.0f, 0.0f, 30),
      level(def)
{
    world.scrollSpeed = 300.0f;
    world.gravity = 2000.0f;
}



void Game::run()
{
    while (running)
    {
        // timing
        Uint32 now = SDL_GetTicks(); // get how long games been running in milliseconds
        float dt = (now - lastTick) / 1000.0f; // convert  to deltatime
        lastTick = now; // store current time so next frame can compare its deltatime

        // process pending SDL requests (input)
        handleEvents();
        update(dt); // game log ic updates
        render(); // draw
    }
}

void Game::handleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            running = false;

        player.handleInput(event);

        if (state == GameState::LevelComplete)
    {
        if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            int mx = event.button.x;
            int my = event.button.y;

            SDL_Rect restartButton{540, 350, 200, 80};

            if (mx >= restartButton.x &&
                mx <= restartButton.x + restartButton.w &&
                my >= restartButton.y &&
                my <= restartButton.y + restartButton.h)
            {
                restartLevel();
            }
        }
    }
    }
}




void Game::update(float dt)
{
    if (state == GameState::Playing)
    {
        player.update(dt);
        level.update(dt, world);
        checkCollisions();

        if (level.isComplete())
        {
            state = GameState::LevelComplete;
        }
    }
}




void Game::checkCollisions()
{
    SDL_Rect playerBounds = player.getBounds();
    bool isCube = (player.getMode() == GameMode::Cube);

    // Grounding is resolved fresh each frame for cube mode.
    // If no floor/solid collision is found below, player stays airborne.
    if (isCube)
    {
        player.setGrounded(false);
    }

    for (const auto& obstacle : level.getObstacles())
    {
        SDL_Rect obstacleBounds = obstacle.getBounds();

        if (!SDL_HasIntersection(&playerBounds, &obstacleBounds))
            continue;

        // Always lethal 
        if (obstacle.getType() == ObstacleType::Lethal)
        {
            if (!GODMODE)
            {
            player.reset();
            level.reset();
            return;
            }
            
        }

        if (obstacle.getType() == ObstacleType::Finish){
            level.setComplete();
            return;
        }

        // Ship and UFOrules
        if (player.getMode() == GameMode::UFO || player.getMode() == GameMode::Ship)
        {
            if (obstacle.getType() == ObstacleType::Solid)
            {
                // Ship hitting solid = death
                player.reset();
                level.reset();
                return;
            }

            if (obstacle.getType() == ObstacleType::Floor)
            {
                float obstacleTop = obstacleBounds.y;
                float playerBottom = playerBounds.y + playerBounds.h;

                // Clamp to floor but NEVER grounded
                if (playerBottom > obstacleTop && player.getVy() > 0)
                {
                    player.setY(obstacleTop - playerBounds.h);
                    player.setVy(0);
                }
            }

            continue; // skip Cube logic
        }

        //  Cube rules 
        if (isCube)
        {
            if (obstacle.getType() == ObstacleType::Solid ||
                obstacle.getType() == ObstacleType::Floor)
            {
                float obstacleTop = obstacleBounds.y;
                float playerBottom = playerBounds.y + playerBounds.h;

                if (player.getVy() >= 0 &&
                    playerBounds.y < obstacleTop &&
                    playerBottom > obstacleTop)
                {
                    player.setY(obstacleTop - playerBounds.h);
                    player.setVy(0);
                    player.setGrounded(true);
                }
            }
        }

        
    }



    for (auto& portal : level.getPortals())
    {
        if (!portal.isActive()) continue;

        SDL_Rect portalBounds = portal.getBounds();
        if (SDL_HasIntersection(&playerBounds, &portalBounds))
        {
            player.transform(portal);
            portal.deactivate();
        }
            else
        {
                portal.activate();
        }
    }
}

void Game::render()
{
    SDL_SetRenderDrawColor(renderer, 170, 220, 255, 255);
    SDL_RenderClear(renderer);

    player.render(renderer);
    level.render(renderer);

    if (state == GameState::LevelComplete)
    {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);

        SDL_Rect overlay{0, 0, 1280, 720};
        SDL_RenderFillRect(renderer, &overlay);

        SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);

        SDL_Rect restartButton{540, 350, 200, 80};
        SDL_RenderFillRect(renderer, &restartButton);
    }

    SDL_RenderPresent(renderer);

}

void Game::restartLevel()
{
    level.reset();
    player.reset();
    state = GameState::Playing;
}
