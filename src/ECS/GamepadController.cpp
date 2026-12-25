#include "ECS/GamepadController.h"
#include "Logger.h"

#include <cmath>

GamepadController::~GamepadController() {
  if (controller) {
    SDL_CloseGamepad(controller);
  }
}

void GamepadController::onControllerDisconnected(SDL_JoystickID instanceId) {
  if (controller == nullptr || SDL_GetGamepadID(controller) != instanceId) {
    return;
  }

  SDL_CloseGamepad(controller);
  controller = nullptr;
  aimingWithGamepad = false;
  aimDirection = Vector2D(0.0f, 0.0f);
  movementVelocity = Vector2D(0.0f, 0.0f);
}

void GamepadController::processMovement() {
  if (controller == nullptr || sprite == nullptr) {
    movementVelocity = Vector2D(0.0f, 0.0f);
    return;
  }

  Sint16 xAxis = SDL_GetGamepadAxis(
      controller, SDL_GamepadAxis::SDL_GAMEPAD_AXIS_LEFTX);
  Sint16 yAxis = SDL_GetGamepadAxis(
      controller, SDL_GamepadAxis::SDL_GAMEPAD_AXIS_LEFTY);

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

  if (SDL_GetGamepadButton(
          controller,
          SDL_GamepadButton::SDL_GAMEPAD_BUTTON_DPAD_UP)) {
    velocityY = Gamepad::DIR_NEGATIVE;
    hasMovementInput = true;
  } else if (SDL_GetGamepadButton(
                 controller,
                 SDL_GamepadButton::SDL_GAMEPAD_BUTTON_DPAD_DOWN)) {
    velocityY = Gamepad::DIR_POSITIVE;
    hasMovementInput = true;
  }

  if (SDL_GetGamepadButton(
          controller,
          SDL_GamepadButton::SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) {
    velocityX = Gamepad::DIR_POSITIVE;
    sprite->spriteFlip = SDL_FLIP_NONE;
    hasMovementInput = true;
  } else if (SDL_GetGamepadButton(
                 controller,
                 SDL_GamepadButton::SDL_GAMEPAD_BUTTON_DPAD_LEFT)) {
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
  if (controller == nullptr) {
    aimingWithGamepad = false;
    aimDirection = Vector2D(0.0f, 0.0f);
    return;
  }

  Sint16 rightX = SDL_GetGamepadAxis(
      controller, SDL_GamepadAxis::SDL_GAMEPAD_AXIS_RIGHTX);
  Sint16 rightY = SDL_GetGamepadAxis(
      controller, SDL_GamepadAxis::SDL_GAMEPAD_AXIS_RIGHTY);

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
  sprite = &entity->getComponent<SpriteComponent>();
  movementVelocity = Vector2D(0.0f, 0.0f);
  aimDirection = Vector2D(0.0f, 0.0f);
  controller = findController();

  if (!controller) {
    Logger::Info("Controller not detected.");
  }
}

void GamepadController::update() {
  if (controller != nullptr && !SDL_GamepadConnected(controller)) {
    onControllerDisconnected(SDL_GetGamepadID(controller));
  }

  if (controller == nullptr) {
    controller = findController();
    if (controller == nullptr) {
      movementVelocity = Vector2D(0.0f, 0.0f);
      aimingWithGamepad = false;
      return;
    }
    Logger::Info("Controller detected.");
  }
  processMovement();
  processAiming();
}

SDL_Gamepad *GamepadController::findController() {
  int count = 0;
  SDL_JoystickID *gamepadIds = SDL_GetGamepads(&count);
  if (gamepadIds == nullptr) {
    if (count > 0) {
      Logger::Error("Could not enumerate gamepads: ", SDL_GetError());
    }
    return nullptr;
  }

  SDL_Gamepad *gamepad = nullptr;
  for (int i = 0; i < count; ++i) {
    gamepad = SDL_OpenGamepad(gamepadIds[i]);
    if (gamepad != nullptr) {
      break;
    }
  }
  SDL_free(gamepadIds);

  if (gamepad == nullptr && count > 0) {
    Logger::Error("Could not open a gamepad: ", SDL_GetError());
  }
  return gamepad;
}