#include <gtest/gtest.h>

#include "PauseMenu.h"

TEST(PauseMenuTest, EnterActivatesResumeByDefault) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_EVENT_KEY_DOWN;
  event.key.key = SDLK_RETURN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, KeyboardNavigationWrapsAndActivates) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_EVENT_KEY_DOWN;
  event.key.key = SDLK_DOWN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.key = SDLK_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.key = SDLK_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.key = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, ControllerNavigationActivatesQuit) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
  event.gbutton.button = SDL_GAMEPAD_BUTTON_DPAD_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.gbutton.button = SDL_GAMEPAD_BUTTON_DPAD_DOWN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.gbutton.button = SDL_GAMEPAD_BUTTON_START;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Quit);
}

TEST(PauseMenuTest, IgnoresRepeatedKeyboardNavigation) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_EVENT_KEY_DOWN;
  event.key.repeat = 1;
  event.key.key = SDLK_DOWN;

  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::None);
  event.key.repeat = 0;
  event.key.key = SDLK_RETURN;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}

TEST(PauseMenuTest, ResetSelectsResume) {
  PauseMenu menu;
  SDL_Event event{};
  event.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
  event.gbutton.button = SDL_GAMEPAD_BUTTON_START;
  menu.handleEvent(event);

  menu.reset();

  event.gbutton.button = SDL_GAMEPAD_BUTTON_START;
  EXPECT_EQ(menu.handleEvent(event), PauseMenuAction::Resume);
}