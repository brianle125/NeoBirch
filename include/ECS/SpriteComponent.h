#pragma once

#include "../AssetManager.h"
#include "../TextureManager.h"
#include "../Game.h"
#include "AnimatorComponent.h"
#include "ECS.h"
#include "TransformComponent.h"
#include <SDL3/SDL.h>

class SpriteComponent : public Component {
private:
  TransformComponent *transform;
  AnimatorComponent *animation = nullptr;
  SDL_Texture *texture;
  SDL_FRect srcRect, destRect;

public:
  SDL_FlipMode spriteFlip = SDL_FLIP_NONE;

  SpriteComponent();
  SpriteComponent(TextureId id);

  ~SpriteComponent() override;

  void setTex(TextureId id);

  void init() override;
  void update() override;
  void draw() override;
};