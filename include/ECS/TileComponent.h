#pragma once

#include "../Vector2D.h"
#include "ECS.h"
#include <SDL.h>

enum class TextureId;

class TileComponent : public Component {
public:
  TileComponent();
  ~TileComponent() override;

  TileComponent(int srcX, int srcY, int xpos, int ypos, int tsize, int tscale,
                TextureId id);

  void update() override;
  void draw() override;
private:
  SDL_Texture *texture;
  SDL_Rect srcRect, destRect;
  Vector2D position;
};