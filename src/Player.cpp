#include "Player.h"
#include <iostream>


constexpr float GRAVITY = 2400.0f;
constexpr float JUMP_VELOCITY = -700.0f;
constexpr float GROUND_Y = 400.0f;
constexpr float SHIP_THRUST = 3200.0f;


Player::Player(float x, float y, int size)
    : x(x),
      y(y),
      vy(0.0f),
      size(size),
      grounded(false),
      mode(GameMode::Cube),
      jumpBuffered(false),
      jumpBufferTime(0.0f)
{
}

void Player::update(float dt)
{
    if (jumpBuffered && isGrounded())
    {
        setVy(-700.0f);
        setGrounded(false);
        jumpBuffered = false;
    }

    jumpBufferTime -= dt;
    if (jumpBufferTime <= 0.0f)
        jumpBuffered = false;

    if (mode == GameMode::Ship && thrusting)
    {
        vy -= 3000.0f * dt;   // start here
    }

    std::cout
    << "[UPDATE] mode=" << static_cast<int>(mode)
    << " vy=" << vy
    << " grounded=" << grounded
    << "\n";

    prevY = y;
    handleGravity(dt);
}

void Player::handleGravity(float dt)
{
    float gravity = GRAVITY;

    if (mode == GameMode::Ship)
        gravity = GRAVITY * 0.6f;   // ship gravity much lower

    else if (mode == GameMode::UFO)
        gravity = GRAVITY * 1;    // UFO medium gravity

    // cube uses full gravity

    if (!grounded || mode == GameMode::Ship || mode == GameMode::UFO)
    {
        vy += gravity * dt;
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
    mode = GameMode::Cube;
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
   if (mode == GameMode::Ship)
        return;

    grounded = isGrounded;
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

    std::cout
        << "[TRANSFORM] from mode=" << static_cast<int>(mode)
        << " to mode=" << static_cast<int>(newMode)
        << "\n";

    if (mode == newMode)
        return;

    mode = newMode;

    vy = 0.0f;
    grounded = false;

    std::cout
        << "[TRANSFORM DONE] current mode=" << static_cast<int>(mode)
        << "\n";
}


void Player::handleInput(const SDL_Event& event)
{
    switch (mode)
    {
        case GameMode::Cube:
            handleCubeInput(event);
            break;

        case GameMode::Ship:
            handleShipInput(event);
            break;

        case GameMode::UFO:
            handleUFOInput(event);
            break;
    }
}

void Player::handleCubeInput(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN &&
        event.key.keysym.sym == SDLK_SPACE &&
        !event.key.repeat)
    {
        jumpBuffered = true;
        jumpBufferTime = 0.15f;
    }
}

void Player::handleUFOInput(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN &&
        event.key.keysym.sym == SDLK_SPACE &&
        !event.key.repeat)
    {
        vy = -600.0f; // single hop
    }
}


void Player::handleShipInput(const SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN &&
        event.key.keysym.sym == SDLK_SPACE)
    {
        thrusting = true;
    }

    if (event.type == SDL_KEYUP &&
        event.key.keysym.sym == SDLK_SPACE)
    {
        thrusting = false;
    }
}





void Player::onJumpOccured()
{
    jumpBuffered = true;
    jumpBufferTime = 0.15f;
}

