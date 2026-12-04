#pragma once
#include "SDL.h"
#include "SDL_ttf.h"
#include "Widget.h"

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

constexpr size_t MenuOptions = 2;

class PauseMenu {
public:
  PauseMenu(SDL_Renderer* renderer, TTF_Font* font);
  PauseMenu();

  
  PauseMenuAction handleEvent(const SDL_Event& event);

  void init();
  void render(SDL_Renderer* renderer);
  void reset();
  

private:
  void moveSelection(Select direction);
  int selectedIndex;
  std::vector<Widget> widgets;
  std::vector<SDL_Texture*> widgetTextures;
  Widget* currentWidget;
};