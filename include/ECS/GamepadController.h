#pragma once

#include "../Vector2D.h"
#include "ECS.h"
#include "TransformComponent.h"
#include "SpriteComponent.h"

#include <SDL3/SDL_gamepad.h>

static constexpr int JOYSTICK_DEAD_ZONE = 4000;

namespace Gamepad {
  enum Direction { 
    DIR_NONE = 0, 
    DIR_POSITIVE = 1, 
    DIR_NEGATIVE = -1 
  };
}


class GamepadController : public Component {
public:
  ~GamepadController() override;
  void onControllerDisconnected(SDL_JoystickID instanceId);
  void processMovement();
  void processAiming();
  void init() override;
  void update() override;

  Vector2D getAimDirection() const;
  bool isAimingWithGamepad() const;
  Vector2D getMovementVelocity() const;

private:
  SDL_Gamepad *findController();

  SpriteComponent *sprite = nullptr;
  SDL_Gamepad *controller = nullptr;
  Vector2D aimDirection;
  Vector2D movementVelocity;
  bool aimingWithGamepad = false;
};