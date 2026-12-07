#include "ECS/AnimatorComponent.h"
#include <SDL.h>

AnimatorComponent::AnimatorComponent() = default;

AnimatorComponent::~AnimatorComponent() = default;

void AnimatorComponent::addAnimation(const std::string &name, int row,
                                      int frameCount, int frameDurationMs) {
  if (frameCount <= 0 || frameDurationMs <= 0) {
    return;
  }

  animations.insert_or_assign(
      name, Animation(row, frameCount, frameDurationMs));
}

void AnimatorComponent::playAnimation(const std::string &name) {
  const auto animation = animations.find(name);
  if (animation == animations.end() || currentAnimation == name) {
    return;
  }

  currentAnimation = name;
  currentRow = animation->second.row;
  frameCount = animation->second.frameCount;
  frameDurationMs = animation->second.frameDurationMs;
  frameIndex = 0;
  elapsedFrameMs = 0;
}

void AnimatorComponent::init() {
  lastUpdateTicks = SDL_GetTicks();
}

void AnimatorComponent::update() {
  const std::uint32_t currentTicks = SDL_GetTicks();
  const std::uint32_t deltaTicks = currentTicks - lastUpdateTicks;
  lastUpdateTicks = currentTicks;

  if (currentAnimation.empty()) {
    return;
  }

  elapsedFrameMs += deltaTicks;
  const std::uint64_t framesToAdvance = elapsedFrameMs / frameDurationMs;
  frameIndex = static_cast<int>((frameIndex + framesToAdvance) % frameCount);
  elapsedFrameMs %= frameDurationMs;
}

int AnimatorComponent::currentFrame() const noexcept { return frameIndex; }

int AnimatorComponent::animationRow() const noexcept { return currentRow; }