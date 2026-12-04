#pragma once
#include "SDL.h"
#include "SDL_ttf.h"

#include <cstddef>
#include <string>
#include <utility>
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


struct PauseMenuNode {
  std::string label;
  PauseMenuAction action = PauseMenuAction::None;
  std::vector<PauseMenuNode> children;
  size_t selectedIndex = 0;

  PauseMenuNode(std::string label = {},
                PauseMenuAction action = PauseMenuAction::None)
      : label(std::move(label)), action(action) {}
};

class PauseMenu {
public:
  PauseMenu();

  PauseMenuAction handleEvent(const SDL_Event& event);
  void render(SDL_Renderer* renderer, TTF_Font* menuFont);
  void reset();

  PauseMenuNode& rootMenu();

private:
  void moveSelection(Select direction);
  PauseMenuNode& activeMenu();
  PauseMenuNode& selectedNode();
  void resetSelection(PauseMenuNode& node);
  bool goBack();

  PauseMenuNode root;
  std::vector<size_t> menuPath;
};