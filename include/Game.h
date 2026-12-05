#pragma once

#include "SDL.h"
#include "SDL_image.h"
#include "SDL_mixer.h"
#include "GameState.h"
#include "PauseMenu.h"

#include <iostream>
#include <memory>
#include <vector>

class AssetManager;
class ColliderComponent;
class CameraSystem;
class PhysicsSystem;
class ProjectileSystem;

class Game {
public:
  Game();
  ~Game();

  void init(const char *title, int width, int height, bool fullscreen);
  void handleEvents();
  void togglePause();

  void update();
  bool running();
  void render();

  void enterGameOver(); 

  static SDL_Renderer *renderer;
  static SDL_Event event;
  static bool isRunning;
  static SDL_Rect camera;
  static std::unique_ptr<AssetManager> assets;
  enum groupLabels : std::size_t {
    groupMap,
    groupPlayers,
    groupMobs,
    groupColliders,
    groupProjectiles
  };

private:
  void handlePauseMenuAction(PauseMenuAction action);

  GameState state;
  PauseMenu pauseMenu;
  SDL_Window *window;
  std::unique_ptr<CameraSystem> cameraSystem;
  std::unique_ptr<PhysicsSystem> physicsSystem;
  std::unique_ptr<ProjectileSystem> projectileSystem;
};