#include "ECS/GamepadController.h"
#include "Logger.h"

#include <cmath>

GamepadController::~GamepadController() {
  if (controller) {
    SDL_GameControllerClose(controller);
  }
}

void GamepadController::onControllerDisconnected() {
  if (controller) {
    SDL_GameControllerClose(controller);
    controller = nullptr;
  }
  aimingWithGamepad = false;
  aimDirection = aimDirection.Zero();
  movementVelocity = movementVelocity.Zero();
}

void GamepadController::processMovement() {
  Sint16 xAxis = SDL_GameControllerGetAxis(
      controller, SDL_GameControllerAxis::SDL_CONTROLLER_AXIS_LEFTX);
  Sint16 yAxis = SDL_GameControllerGetAxis(
      controller, SDL_GameControllerAxis::SDL_CONTROLLER_AXIS_LEFTY);

  int velocityX = 0;
  int velocityY = 0;
  bool hasMovementInput = std::abs(xAxis) > JOYSTICK_DEAD_ZONE ||
                          std::abs(yAxis) > JOYSTICK_DEAD_ZONE;
  
  if (xAxis < -JOYSTICK_DEAD_ZONE) {
    velocityX = Gamepad::DIR_NEGATIVE;
    sprite->spriteFlip = SDL_FLIP_HORIZONTAL;
  } else if (xAxis > JOYSTICK_DEAD_ZONE) {
    velocityX = Gamepad::DIR_POSITIVE;
    sprite->spriteFlip = SDL_FLIP_NONE;
  }

  if (yAxis < -JOYSTICK_DEAD_ZONE) {
    velocityY = Gamepad::DIR_NEGATIVE;
  } else if (yAxis > JOYSTICK_DEAD_ZONE) {
    velocityY = Gamepad::DIR_POSITIVE;
  }

  if (SDL_GameControllerGetButton(
          controller,
          SDL_GameControllerButton::SDL_CONTROLLER_BUTTON_DPAD_UP)) {
    velocityY = Gamepad::DIR_NEGATIVE;
    hasMovementInput = true;
  } else if (SDL_GameControllerGetButton(
                 controller,
                 SDL_GameControllerButton::SDL_CONTROLLER_BUTTON_DPAD_DOWN)) {
    velocityY = Gamepad::DIR_POSITIVE;
    hasMovementInput = true;
  }

  if (SDL_GameControllerGetButton(
          controller,
          SDL_GameControllerButton::SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) {
    velocityX = Gamepad::DIR_POSITIVE;
    sprite->spriteFlip = SDL_FLIP_NONE;
    hasMovementInput = true;
  } else if (SDL_GameControllerGetButton(
                 controller,
                 SDL_GameControllerButton::SDL_CONTROLLER_BUTTON_DPAD_LEFT)) {
    velocityX = Gamepad::DIR_NEGATIVE;
    sprite->spriteFlip = SDL_FLIP_HORIZONTAL;
    hasMovementInput = true;
  }

  if (hasMovementInput) {
    movementVelocity = Vector2D(static_cast<float>(velocityX),
                                static_cast<float>(velocityY));
  } else {
    movementVelocity = Vector2D(0.0f, 0.0f);
  }
}

void GamepadController::processAiming() {
  Sint16 rightX = SDL_GameControllerGetAxis(
      controller, SDL_GameControllerAxis::SDL_CONTROLLER_AXIS_RIGHTX);
  Sint16 rightY = SDL_GameControllerGetAxis(
      controller, SDL_GameControllerAxis::SDL_CONTROLLER_AXIS_RIGHTY);

  float x = static_cast<float>(rightX);
  float y = static_cast<float>(rightY);
  float magnitude = std::sqrt(x * x + y * y);

  aimingWithGamepad = magnitude > JOYSTICK_DEAD_ZONE;
  if (aimingWithGamepad) {
    aimDirection = Vector2D(x / magnitude, y / magnitude);
  }
}

Vector2D GamepadController::getAimDirection() const { return aimDirection; }

Vector2D GamepadController::getMovementVelocity() const {
  return movementVelocity;
}

bool GamepadController::isAimingWithGamepad() const {
  return aimingWithGamepad;
}

void GamepadController::init() {
  shooter = &entity->getComponent<ShootingComponent>();
  sprite = &entity->getComponent<SpriteComponent>();
  movementVelocity = Vector2D(0.0f, 0.0f);
  controller = findController();

  if (!controller) {
    Logger::Info("Controller not detected.");
  }
}

void GamepadController::update() {
  if (!controller) {
    controller = findController();
    if (!controller)
      return;
    Logger::Info("Controller detected.");
  }
  processMovement();
  processAiming();
}

SDL_GameController *GamepadController::findController() {
  for (int i = 0; i < SDL_NumJoysticks(); i++) {
    if (SDL_IsGameController(i)) {
      return SDL_GameControllerOpen(i);
    }
  }

  return nullptr;
}