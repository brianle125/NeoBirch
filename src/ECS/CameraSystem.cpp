#include "ECS/CameraSystem.h"

CameraSystem::CameraSystem(SDL_FRect &cam) : camera(cam) {}

void CameraSystem::update(std::vector<Entity *> &players) {
  for (auto &player : players) {
    if (!player->isActive())
      continue;

    auto &transform = player->getComponent<TransformComponent>();

    camera.x = transform.position.x - xOffset;
    camera.y = transform.position.y - yOffset;

    if (camera.x < 0)
      camera.x = 0;
    if (camera.y < 0)
      camera.y = 0;
    if (camera.x > camera.w)
      camera.x = camera.w;
    if (camera.y > camera.h)
      camera.y = camera.h;

    break;
  }
}