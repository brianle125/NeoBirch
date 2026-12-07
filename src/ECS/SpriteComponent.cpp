#include "ECS/SpriteComponent.h"

SpriteComponent::SpriteComponent() = default;

SpriteComponent::SpriteComponent(TextureId id) { setTex(id); }

SpriteComponent::~SpriteComponent() = default;

void SpriteComponent::setTex(TextureId id) {
  texture = Game::assets->GetTexture(id);
}

void SpriteComponent::init() {
  transform = &entity->getComponent<TransformComponent>();
  if (entity->hasComponent<AnimatorComponent>()) {
    animation = &entity->getComponent<AnimatorComponent>();
  }
  srcRect.x = srcRect.y = 0;
  srcRect.w = transform->width;
  srcRect.h = transform->height;
}

void SpriteComponent::update() {
  srcRect.x = animation ? animation->currentFrame() * srcRect.w : 0;
  srcRect.y = animation ? animation->animationRow() * srcRect.h : 0;

  destRect.x = static_cast<int>(transform->position.x - Game::camera.x);
  destRect.y = static_cast<int>(transform->position.y - Game::camera.y);
  destRect.w = transform->width * transform->scale;
  destRect.h = transform->height * transform->scale;
}

void SpriteComponent::draw() {
  TextureManager::Draw(texture, srcRect, destRect, spriteFlip);
}