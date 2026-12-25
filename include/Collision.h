#pragma once
#include <SDL3/SDL.h>
#include "ECS/ColliderComponent.h"

class ColliderComponent;

class Collision {
public:
  static bool AABB(const SDL_FRect &recA, const SDL_FRect &recB);
  static bool AABB(const ColliderComponent &colA,
                   const ColliderComponent &colB);
};
