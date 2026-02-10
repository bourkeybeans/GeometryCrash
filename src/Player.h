#pragma once
#include <SDL.h>
#include "Portal.h"

enum class GameMode{
    Ship,
    Cube,
    Wave,
    Ball,
    UFO
};

class Player {
    public:
        Player(float x, float y, int size);

        void update(float dt);
        void render(SDL_Renderer* renderer);

        void handleGravity(float dt);
        void handleGrounding();

        void reset();
        void transform(const Portal& portal);
        void onJumpOccured();

        void handleInput(const SDL_Event& event);
        void handleCubeInput(const SDL_Event& event);
        void handleUFOInput(const SDL_Event& event);
        void handleShipInput(const SDL_Event& event);


        SDL_Rect getBounds() const;
        void setY(float y);
        void setVy(float vy);
        void setGrounded(bool isGrounded);
        float getVy();
        float getPrevY();
        void setPrevY(float py);
        GameMode getMode();
        bool isGrounded() const;


    private:
        float x;
        float y;
        float vy;
        float prevY;
        int size;
        bool grounded;
        GameMode mode;
        bool jumpBuffered;
        float jumpBufferTime;
        bool thrusting = false;
};