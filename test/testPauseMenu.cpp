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
  event.key.keysym.sym = SDLK_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.keysym.sym = SDLK_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.keysym.sym = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, ControllerNavigationActivatesQuit) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_CONTROLLERBUTTONDOWN;
  event.cbutton.button = SDL_CONTROLLER_BUTTON_DPAD_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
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