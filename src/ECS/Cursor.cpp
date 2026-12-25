#include "ECS/Cursor.h"

#include "ECS/GamepadController.h"
#include "Game.h"

#include <cmath>

void Cursor::init() {
  transform = &entity->getComponent<TransformComponent>();
  gamepad = &entity->getComponent<GamepadController>();
  texture = TextureManager::LoadTexture("assets/aimer.png");

  float mouseX, mouseY;
  SDL_GetMouseState(&mouseX, &mouseY);
  lastMouseX = mouseX;
  lastMouseY = mouseY;
  initializedMousePosition = true;
  pos = Vector2D(mouseX + Game::camera.x, mouseY + Game::camera.y);
}

void Cursor::update() {
  float mouseX, mouseY;
  SDL_GetMouseState(&mouseX, &mouseY);

  bool mouseMoved = !initializedMousePosition ||
                    mouseX != lastMouseX || mouseY != lastMouseY;
  initializedMousePosition = true;
  lastMouseX = mouseX;
  lastMouseY = mouseY;

  if (mouseMoved) {
    aimingFromGamepad = false;
  }

  bool gamepadIsAiming = gamepad->isAimingWithGamepad();
  if (gamepadIsAiming) {
    if (!gamepadWasAiming && !mouseMoved) {
      aimingFromGamepad = true;
    }

  }

  if (aimingFromGamepad) {
    if (gamepadIsAiming) {
      Vector2D playerPos = transform->position;
      float centerOffsetX =
          (Config::SPRITE_RESOLUTION / 2) * transform->scale;
      float centerOffsetY =
          (Config::SPRITE_RESOLUTION / 2) * transform->scale;
      Vector2D playerCenter =
          playerPos + Vector2D(centerOffsetX, centerOffsetY);
      pos = playerCenter + (gamepad->getAimDirection() * 200.0f);
    }
  } else {
    pos = Vector2D(mouseX + Game::camera.x, mouseY + Game::camera.y);
  }

  gamepadWasAiming = gamepadIsAiming;
}

void Cursor::draw() {
  Vector2D playerPos = transform->position;

  float centerOffsetX = (Config::SPRITE_RESOLUTION / 2) * transform->scale;
  float centerOffsetY = (Config::SPRITE_RESOLUTION / 2) * transform->scale;
  Vector2D playerCenter = playerPos + Vector2D(centerOffsetX, centerOffsetY);
  Vector2D direction = pos - playerCenter;
  int aimerLength = 200;

  Vector2D normalizedDirection = direction.normalize();
  int startX = static_cast<int>(playerCenter.x - Game::camera.x);
  int startY = static_cast<int>(playerCenter.y - Game::camera.y);

  if (texture == nullptr || Game::renderer == nullptr) {
    return;
  }

  float aimerW = 0.0f;
  float aimerH = 0.0f;
  if (!SDL_GetTextureSize(texture, &aimerW, &aimerH)) {
    return;
  }

  SDL_FRect dest{
      static_cast<float>(startX), static_cast<float>(startY) - aimerH / 2.0f,
      aimerW / 2.0f, aimerH};
  if (aimerW <= 0.0f || aimerH <= 0.0f) {
    dest.w = static_cast<float>(aimerLength);
    dest.h = static_cast<float>(aimerLength);
    dest.y = static_cast<float>(startY) - dest.h / 2.0f;
  }

  SDL_FPoint center = {0.0f, dest.h / 2.0f};

  float angle = std::atan2(normalizedDirection.y, normalizedDirection.x) *
                180.0f / std::numbers::pi_v<float>;

  SDL_SetRenderDrawColor(Game::renderer, 255, 255, 255, 255);
  SDL_RenderTextureRotated(Game::renderer, texture, NULL, &dest, angle, &center,
                   SDL_FLIP_NONE);
}

Vector2D Cursor::getCursorPosition() { return pos; }