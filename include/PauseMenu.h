#pragma once
#include "SDL.h"
#include "Widget.h"

#include <vector>

enum class PauseMenuAction {
  None,
  Resume,
  Quit
};

constexpr size_t MenuOptions = 2;

class PauseMenu {
public:
  PauseMenu();

  PauseMenuAction handleEvent(const SDL_Event& event);
  void render(SDL_Renderer* renderer);
  void reset();
  

private:
  void moveSelection(int direction);
  int selectedIndex;
  std::vector<Widget> widgets;
  std::vector<SDL_Texture*> widgetTextures;
  Widget* currentWidget;
};