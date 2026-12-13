#include "ECS/KeyboardController.h"

void KeyboardController::init() {
  sprite = &entity->getComponent<SpriteComponent>();
  shooter = &entity->getComponent<ShootingComponent>();
  movementVelocity = Vector2D(0.0f, 0.0f);
}

void KeyboardController::update() {
  float mouseX;
  float mouseY;
  SDL_GetMouseState(&mouseX, &mouseY);

  Vector2D target(mouseX + Game::camera.x,
                  mouseY + Game::camera.y);

  const bool *keyState = SDL_GetKeyboardState(NULL);

  float velocityX = DIR_NONE;
  float velocityY = DIR_NONE;

  if (keyState[SDL_SCANCODE_W]) {
    velocityY = DIR_NEGATIVE;
  } else if (keyState[SDL_SCANCODE_S]) {
    velocityY = DIR_POSITIVE;
  }

  if (keyState[SDL_SCANCODE_A]) {
    velocityX = DIR_NEGATIVE;
    sprite->spriteFlip = SDL_FLIP_HORIZONTAL;
  } else if (keyState[SDL_SCANCODE_D]) {
    velocityX = DIR_POSITIVE;
    sprite->spriteFlip = SDL_FLIP_NONE;
  }

  movementVelocity = Vector2D(velocityX, velocityY);
}

Vector2D KeyboardController::getMovementVelocity() const {
  return movementVelocity;
}