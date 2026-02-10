#include "Player.h"
#include <iostream>


constexpr float GRAVITY = 2000.0f;
constexpr float JUMP_VELOCITY = -700.0f;
constexpr float GROUND_Y = 400.0f;

Player::Player(float x, float y, int size)
    : x(x),
      y(y),
      vy(0.0f),
      size(size),
      grounded(false),
      mode(GameMode::Cube)
{
}

void Player::update(float dt)
{
    prevY = y;
    handleGravity(dt);
}

void Player::handleGravity(float dt)
{
    if (!grounded)
    {
        vy += GRAVITY * dt;
        y += vy * dt;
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

SDL_Rect Player::getBounds() const
{
    return SDL_Rect{
        static_cast<int>(x),
        static_cast<int>(y),
        size,
        size
    };
}

void Player::reset(){
    x = 200.0f;
    y = 0.0f;
}

void Player::setY(float y){
    this->y = y;
}

void Player::setVy(float vy){
    this->vy = vy;
}

float Player::getVy(){
    return this->vy;
}

void Player::setGrounded(bool isGrounded){
    this->grounded = isGrounded;
}

GameMode Player::getMode(){
    return this->mode;
}

float Player::getPrevY(){
    return this->prevY;
}

void Player::setPrevY(float py){
    this->prevY = py;
}

bool Player::isGrounded() const{
    return grounded;
}


void Player::transform(const Portal& portal)
{
    GameMode newMode = static_cast<GameMode>(portal.getType());
    std::cout << "GameMode changed\n";

    if (mode == newMode)
        return;

    mode = newMode;

    // reset motion when switching modes
    vy = 0.0f;
    grounded = false;

    std::cout << "GameMode changed\n";
}


void Player::handleInput(const Uint8* keys){
{
    switch (mode)
    {
        case GameMode::Cube:
            handleCubeInput(keys);
            break;

        case GameMode::Ship:
            handleShipInput(keys);
            break;

        case GameMode::Wave:
            handleWaveInput(keys);
            break;
    }
}


}