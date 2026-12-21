#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Widget.h"

#include <functional>
#include <memory>
#include <vector>

enum class PauseMenuAction {
  None,
  Resume,
  Quit
};

enum Select {
	Up = -1,
	Down = 1
};


class PauseMenu {
public:
  explicit PauseMenu(std::function<void(int)> onVolumeChanged = {});

  PauseMenuAction handleEvent(const SDL_Event& event);
  void render(SDL_Renderer* renderer, TTF_Font* menuFont);
  void reset();
  

private:
  void navigateSelection(Select direction);
  void adjustSelection(int direction); 
  PauseMenuAction chooseSelection();

  void goBack();
  void renderWidget(const Widget& widget, bool selected, SDL_Renderer* renderer,
                    TTF_Font* menuFont);
  void renderText(const std::string& text, int x, int y, SDL_Color color,
                  SDL_Renderer* renderer, TTF_Font* menuFont);
  void renderButton(const ButtonWidget& button, SDL_Color color,
                    SDL_Renderer* renderer, TTF_Font* menuFont);
  void renderSelect(const SelectWidget& select, SDL_Color color,
                    SDL_Renderer* renderer, TTF_Font* menuFont);
  void renderSlider(const SliderWidget& slider, SDL_Color color,
                    SDL_Renderer* renderer, TTF_Font* menuFont);
  void renderSubmenu(const MenuWidget& submenu, SDL_Color color,
                     SDL_Renderer* renderer, TTF_Font* menuFont);

  MenuWidget rootMenu{};
  std::vector<MenuWidget*> menuStack;
  std::vector<size_t> selectionIndices;
};