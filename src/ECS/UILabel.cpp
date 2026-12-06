#include "ECS/UILabel.h"

#include "AssetManager.h"
#include "Game.h"

UILabel::UILabel(int xpos, int ypos, const std::string &text, FontId font,
                 SDL_Color &colour)
    : labelText(text), labelFont(font), textColour(colour), labelTexture(nullptr) {
  position.x = xpos;
  position.y = ypos;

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
      Game::assets->GetFont(font), text.c_str(), textColour, 0);
  if (!surf) {
    return;
  }

  labelTexture = SDL_CreateTextureFromSurface(Game::renderer, surf);
  SDL_FreeSurface(surf);

  if (labelTexture) {
    SDL_QueryTexture(labelTexture, nullptr, nullptr, &position.w, &position.h);
  }
}

void UILabel::draw() {
  if (labelTexture) {
    SDL_RenderCopy(Game::renderer, labelTexture, nullptr, &position);
  }
}