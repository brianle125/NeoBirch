#include "SDL.h"
#include "SDL_gamecontroller.h"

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
};