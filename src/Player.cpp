#include "Player.h"

constexpr float GRAVITY = 2000.0f;
constexpr float JUMP_VELOCITY = -700.0f;
constexpr float GROUND_Y = 400.0f;

Player::Player(float x, float y, int size)
    : x(x),
      y(y),
      vy(0.0f),
      size(size),
      onGround(false)
{
}

void Player::update(float dt)
{
    // Apply gravity
    vy += GRAVITY * dt;
    y += vy * dt;

    // Ground collision
    if (y >= GROUND_Y)
    {
        y = GROUND_Y;
        vy = 0.0f;
        onGround = true;
    }
}

void Player::handleGravity(float dt)
{
    vy += GRAVITY * dt;
    y += vy * dt;
}

void Player::handleJumping()
{
    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    if (keys[SDL_SCANCODE_SPACE] && onGround)
    {
        vy = JUMP_VELOCITY;
        onGround = false;
    }
}


void Player::handleGrounding()
{
    if (y >= GROUND_Y)
    {
        y = GROUND_Y;
        vy = 0.0f;
        onGround = true;
    }
}

void Player::render(SDL_Renderer* renderer)
{
    SDL_Rect rect{
        static_cast<int>(x),
        static_cast<int>(y),
        size,
        size
    };

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

