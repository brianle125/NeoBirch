#include "Collision.h"
#include "ECS/ColliderComponent.h"

bool Collision::AABB(const SDL_FRect &recA, const SDL_FRect &recB) {
  return (recA.x < recB.x + recB.w) &&
         (recA.x + recA.w > recB.x) &&
         (recA.y < recB.y + recB.h) &&
         (recA.y + recA.h > recB.y);
}

bool Collision::AABB(const ColliderComponent &colA,
                     const ColliderComponent &colB) {
  return AABB(colA.collider, colB.collider);
}