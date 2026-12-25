#include "ECS/UILabel.h"

UILabel::UILabel(int xpos, int ypos, const std::string &text, FontId font,
                 SDL_Color &colour)
    : labelText(text), labelFont(font), textColour(colour), labelTexture(nullptr) {
  position.x = static_cast<float>(xpos);
  position.y = static_cast<float>(ypos);

  SetLabelText(labelText, labelFont);
}

UILabel::~UILabel() {
  if (labelTexture) {
    SDL_DestroyTexture(labelTexture);
  }
}

void UILabel::SetLabelText(const std::string &text, FontId font) {
  if (labelTexture) {
    SDL_DestroyTexture(labelTexture);
    labelTexture = nullptr;
  }

  SDL_Surface *surf = TTF_RenderText_Blended_Wrapped(
      Game::assets->GetFont(font), text.c_str(), 0, textColour, 0);
  if (!surf) {
    return;
  }

  labelTexture = SDL_CreateTextureFromSurface(Game::renderer, surf);
  position.w = static_cast<float>(surf->w);
  position.h = static_cast<float>(surf->h);
  SDL_DestroySurface(surf);
}

void UILabel::draw() {
  if (labelTexture) {
    SDL_RenderTexture(Game::renderer, labelTexture, nullptr, &position);
  }
}