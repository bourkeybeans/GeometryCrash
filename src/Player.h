#pragma once
#include <SDL.h>



class Player {
    public:
        Player(float x, float y, int size);

        void update(float dt);
        void render(SDL_Renderer* renderer);
        void handleJumping();
        void handleGravity(float dt);
        void handleGrounding();

    private:
        float x;
        float y;
        float vy;
        int size;
        bool isGrounded;
}