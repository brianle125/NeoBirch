#include <gtest/gtest.h>

#include "PauseMenu.h"

TEST(PauseMenuTest, EnterActivatesResumeByDefault) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_KEYDOWN;
  event.key.keysym.sym = SDLK_RETURN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, KeyboardNavigationWrapsAndActivates) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_KEYDOWN;
  event.key.keysym.sym = SDLK_DOWN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Quit);

  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, ControllerNavigationActivatesQuit) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_CONTROLLERBUTTONDOWN;
  event.cbutton.button = SDL_CONTROLLER_BUTTON_DPAD_DOWN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.cbutton.button = SDL_CONTROLLER_BUTTON_START;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Quit);
}

TEST(PauseMenuTest, IgnoresRepeatedKeyboardNavigation) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_KEYDOWN;
  event.key.repeat = 1;
  event.key.keysym.sym = SDLK_DOWN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.repeat = 0;
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, ResetSelectsResume) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_CONTROLLERBUTTONDOWN;
  event.cbutton.button = SDL_CONTROLLER_BUTTON_START;
  menu.handleEvent(event);

  menu.reset();

  event.cbutton.button = SDL_CONTROLLER_BUTTON_START;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, EnteringSubmenuReplacesBaseMenu) {
  PauseMenu menu;
  PauseMenuNode& settings = menu.rootMenu().children.emplace_back("Settings");
  settings.children.emplace_back("Difficulty");
  settings.children.emplace_back("Controls");

  SDL_Event event{};
  event.type = SDL_KEYDOWN;
  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);

  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
}

TEST(PauseMenuTest, EscapeReturnsToBaseMenu) {
  PauseMenu menu;
  PauseMenuNode& settings = menu.rootMenu().children.emplace_back("Settings");
  settings.children.emplace_back("Difficulty");

  SDL_Event event{};
  event.type = SDL_KEYDOWN;

  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  menu.handleEvent(event);

  event.key.keysym.sym = SDLK_ESCAPE;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_UP;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Quit);
}

TEST(PauseMenuTest, ResetLeavesNestedMenu) {
  PauseMenu menu;
  PauseMenuNode& settings = menu.rootMenu().children.emplace_back("Settings");
  settings.children.emplace_back("Difficulty");

  SDL_Event event{};
  event.type = SDL_KEYDOWN;
  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_DOWN;
  menu.handleEvent(event);
  event.key.keysym.sym = SDLK_RETURN;
  menu.handleEvent(event);

  menu.reset();

  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}