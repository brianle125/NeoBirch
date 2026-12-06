#pragma once
#include "../Vector2D.h"
#include "ECS.h"

class TransformComponent;

class ShootingComponent : public Component {
public:
  void init() override;
  void playerShoot(const Vector2D &target);

private:
  TransformComponent *transform;
};