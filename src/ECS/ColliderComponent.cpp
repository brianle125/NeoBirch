#include "ECS/ColliderComponent.h"

ColliderComponent::ColliderComponent(std::string t) { tag = t; }

ColliderComponent::ColliderComponent(std::string t, int xpos, int ypos,
                                     int size) {
  tag = t;
  collider.x = static_cast<float>(xpos);
  collider.y = static_cast<float>(ypos);
  collider.h = collider.w = static_cast<float>(size);
}

ColliderComponent::ColliderComponent(std::string t, int xpos, int ypos, int w,
                                     int h) {
  tag = t;
  collider.x = static_cast<float>(xpos);
  collider.y = static_cast<float>(ypos);
  collider.w = static_cast<float>(w);
  collider.h = static_cast<float>(h);
}

void ColliderComponent::init() {
  if (!entity->hasComponent<TransformComponent>()) {
    entity->addComponent<TransformComponent>();
  }

  transform = &entity->getComponent<TransformComponent>();

  tex = TextureManager::LoadTexture("assets/coltex.png");
    srcR = {0.0f, 0.0f, static_cast<float>(Config::TILE_SIZE),
      static_cast<float>(Config::TILE_SIZE)};
    destR = {static_cast<float>(collider.x), static_cast<float>(collider.y),
       static_cast<float>(collider.w), static_cast<float>(collider.h)};
}

void ColliderComponent::update() {
  if (tag != "terrain") {
    collider.x = transform->position.x;
    collider.y = transform->position.y;
    collider.w = static_cast<float>(transform->width) * transform->scale;
    collider.h = static_cast<float>(transform->height) * transform->scale;
  }

  destR = {collider.x - Game::camera.x, collider.y - Game::camera.y,
           collider.w, collider.h};
}

void ColliderComponent::draw() {
  TextureManager::Draw(tex, srcR, destR, SDL_FLIP_NONE);
}