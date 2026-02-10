#pragma once
#include <SDL.h>
#include "Portal.h"

enum class GameMode{
    Cube,
    Ship,
    Wave
};

class Player {
    public:
        Player(float x, float y, int size);

        void update(float dt);
        void render(SDL_Renderer* renderer);
        void handleGravity(float dt);
        void handleGrounding();
        void handleInput(const Uint8* keys);
        void reset();
        void transform(const Portal& portal);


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
};