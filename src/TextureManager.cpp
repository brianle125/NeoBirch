#include "TextureManager.h"
#include "Logger.h"

#include <SDL3_image/SDL_image.h>

SDL_Texture *TextureManager::LoadTexture(const char *texture) {
  SDL_Surface *tempSurface = IMG_Load(texture);
  if (tempSurface == nullptr) {
    Logger::Error("Failed to load image: ", texture, " Error: ",
                  SDL_GetError());
    return nullptr;
  }

  SDL_Texture *tex = SDL_CreateTextureFromSurface(Game::renderer, tempSurface);
  SDL_DestroySurface(tempSurface);
  if (!tex) {
    Logger::Error("Failed to load texture: ", texture, " Error: ",
                  SDL_GetError());
  } else {
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
  }
  return tex;
}

void TextureManager::Draw(SDL_Texture *tex, SDL_FRect src, SDL_FRect dest,
                          SDL_FlipMode flip) {
  if (tex == nullptr || Game::renderer == nullptr) {
    return;
  }

  if (dest.x < (Game::camera.w + dest.w) && dest.x >= -dest.w &&
      dest.y < (Game::camera.h + dest.h) && dest.y >= -dest.h) {
    const SDL_FRect destination = dest;
    SDL_RenderTextureRotated(Game::renderer, tex, &src, &destination, 0.0,
                             nullptr, flip);
  }
}
