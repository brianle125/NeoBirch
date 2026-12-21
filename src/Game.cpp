#include "Game.h"
#include "ECS/AnimatorComponent.h"
#include "AssetManager.h"
#include "AudioMixer.h"
#include "Collision.h"
#include "Config.h"
#include "ECS/Components.h"
#include "ECS/CameraSystem.h"
#include "ECS/InputHandler.h"
#include "ECS/PhysicsSystem.h"
#include "ECS/ProjectileSystem.h"
#include "Logger.h"
#include "Map.h"
#include "TextureManager.h"
#include "Vector2D.h"

#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <sstream>

using namespace Config;

// Map* map;
std::unique_ptr<Map> map;
Manager manager;
AudioMixer mixer;
SDL_Renderer *Game::renderer = nullptr;
SDL_Event Game::event;
SDL_FRect Game::camera = CAMERA_CONFIG;
std::unique_ptr<AssetManager> Game::assets = std::make_unique<AssetManager>(&manager);
bool Game::isRunning = false;

auto &player(manager.addEntity());
auto &label(manager.addEntity());

auto &tiles(manager.getGroup(Game::groupMap));
auto &players(manager.getGroup(Game::groupPlayers));
auto &colliders(manager.getGroup(Game::groupColliders));
auto &projectiles(manager.getGroup(Game::groupProjectiles));

Game::Game() : window(nullptr), pauseMenu([](int volumePercent) {
  mixer.setMusicVolume(volumePercent);
}) {}

Game::~Game() {
  if (renderer != nullptr) {
    SDL_DestroyRenderer(renderer);
    renderer = nullptr;
  }
  if (window != nullptr) {
    SDL_DestroyWindow(window);
    window = nullptr;
  }
  TTF_Quit();
  SDL_Quit();
}

bool Game::running() { return isRunning; }

void Game::init(const char *title, int width, int height, bool fullscreen) {
  SDL_WindowFlags flags = 0;

  Logger::Info("Game started");

  if (fullscreen) {
    flags = SDL_WINDOW_FULLSCREEN;
  }

  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD |
                SDL_INIT_EVENTS)) {
    Logger::Error("Could not initialize SDL: ", SDL_GetError());
    return;
  }

  if (!TTF_Init()) {
    Logger::Error("Could not initialize SDL_ttf: ", SDL_GetError());
    return;
  }

  window = SDL_CreateWindow(title, width, height, flags);
  if (window == nullptr) {
    Logger::Error("Could not create window: ", SDL_GetError());
    return;
  }
  SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

  SDL_Surface *iconSurface = IMG_Load("assets/window.png");
  if (!SDL_SetWindowIcon(window, iconSurface)) {
      Logger::Error("Could not set window icon: ", SDL_GetError());
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (renderer == nullptr) {
    Logger::Error("Could not create renderer: ", SDL_GetError());
    return;
  }
  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

  // Setting vsync prevents a screen tearing issue present in SDL 3.4.0
  // https://github.com/libsdl-org/SDL/issues/14775
  SDL_SetRenderVSync(renderer, 1);  

  // Load Textures and font
  assets->AddTexture(TextureId::Terrain);
  assets->AddTexture(TextureId::Player);
  assets->AddTexture(TextureId::Projectile);
  assets->AddFont(FontId::Arial);
  assets->AddFont(FontId::m5x7, FontSize::SuperLarge);

  map = std::make_unique<Map>(TextureId::Terrain, MAP_SCALE, TILE_SIZE);
  map->LoadMap("assets/map.map", 25, 20);

  // Components must be loaded in based on dependencies
  player.addComponent<TransformComponent>(PLAYER_START_X, PLAYER_START_Y,
                                          PLAYER_HEIGHT, PLAYER_WIDTH,
                                          PLAYER_SCALE);
  auto &playerAnimation = player.addComponent<AnimatorComponent>();
  playerAnimation.addAnimation("Idle", 0, 1, 100);
  playerAnimation.addAnimation("Walk", 1, 3, 100);
  playerAnimation.playAnimation("Idle");
  player.addComponent<SpriteComponent>(TextureId::Player);
  player.addComponent<ShootingComponent>();
  player.addComponent<ColliderComponent>("player");
  player.addComponent<HealthComponent>(0, PLAYER_HEALTH);
  player.addComponent<KeyboardController>();
  player.addComponent<GamepadController>();
  player.addComponent<InputHandler>();
  player.addComponent<Cursor>();
  player.addGroup(groupPlayers);

  cameraSystem = std::make_unique<CameraSystem>(camera);
  physicsSystem = std::make_unique<PhysicsSystem>(manager, colliders);
  projectileSystem = std::make_unique<ProjectileSystem>(projectiles);
  isRunning = true;
}

void Game::handleEvents() {
  while(SDL_PollEvent(&event)) {
    switch (event.type) {
      case SDL_EVENT_KEY_DOWN:
        if (event.key.repeat) {
          break;
        }
        if (event.key.key == SDLK_G) {
          enterGameOver();
        }
        else if (event.key.key == SDLK_P || event.key.key == SDLK_ESCAPE) {
          togglePause();
          mixer.playSound(MENU_SELECT);
        }
        else if (state.isPaused()) {
          handlePauseMenuAction(pauseMenu.handleEvent(event));
        }
        break;
      case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        if (event.gbutton.button == SDL_GAMEPAD_BUTTON_START &&
            !state.isPaused()) {
          togglePause();
          mixer.playSound(MENU_SELECT);
        } else if (state.isPaused()) {
          handlePauseMenuAction(pauseMenu.handleEvent(event));
        }
        break;
      case SDL_EVENT_GAMEPAD_REMOVED:
        player.getComponent<GamepadController>().onControllerDisconnected(
            event.gdevice.which);
        break;
      case SDL_EVENT_QUIT:
        isRunning = false;
        break;
      default:
        break;
    }
  }
}

void Game::togglePause() {
    if (state.current() == GameState::GameOver) {
      return;
    }

    if(state.isPaused()) {
        Logger::Debug("Resumed game");
        state.play();
    } else if (!state.isPaused()) {
        Logger::Debug("Paused game");
        state.pause();
        pauseMenu.reset();
    }
}

void Game::handlePauseMenuAction(PauseMenuAction action) {
  switch (action) {
  case PauseMenuAction::Resume:
    togglePause();
    break;
  case PauseMenuAction::Quit:
    isRunning = false;
    break;
  case PauseMenuAction::None:
    break;
  }
  mixer.playSound(MENU_SELECT);
}

void Game::update() {

  if(!state.canUpdate()) {
    return;
  }

  manager.refresh();
  manager.update();

  physicsSystem->update(players);
  projectileSystem->update(players);
  cameraSystem->update(players);
}

void Game::render() {
  SDL_RenderClear(renderer);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  for (auto &t : tiles) {
    t->draw();
  }

  for (auto &c : colliders) {
    c->draw();
  }

  for (auto &p : players) {
    p->draw();
  }

  for (auto &p : projectiles) {
    p->draw();
  }

  label.draw();

  if(state.isPaused()) pauseMenu.render(renderer, assets->GetFont(FontId::m5x7));

  SDL_RenderPresent(renderer);
}

void Game::enterGameOver() {
  if(!state.end()) {
    return;
  }

  for (auto &p : players) {
    p->removeComponent<SpriteComponent>();
  }

  label.getComponent<UILabel>().SetLabelText("Game Over!", FontId::Arial);
  mixer.playSound(GAME_OVER);
}
