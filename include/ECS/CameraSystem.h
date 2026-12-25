#pragma once

#include "ECS.h"
#include "TransformComponent.h"
#include <SDL3/SDL.h>

static constexpr float xOffset = 400.0f;
static constexpr float yOffset = 320.0f;

class CameraSystem : public System {
public:
    CameraSystem(SDL_FRect& cam);

    void update(std::vector<Entity*>& players) override;
private:
    SDL_FRect& camera;
};