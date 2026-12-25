#pragma once

#include "Animation.h"
#include <SDL3/SDL_timer.h>
#include "ECS.h"
#include <map>
#include <string>
#include <cstdint>


class AnimatorComponent : public Component {
public:
    AnimatorComponent();
    ~AnimatorComponent() override;

    void addAnimation(const std::string &name, int row, int frameCount,
                                        int frameDurationMs);
    void playAnimation(const std::string &name);
    void init() override;
    void update() override;

    int currentFrame() const noexcept;
    int animationRow() const noexcept;

private:
    std::map<std::string, Animation> animations;
    std::string currentAnimation;
    int currentRow = 0;
    int frameCount = 1;
    int frameDurationMs = 100;
    int frameIndex = 0;
    Uint64 elapsedFrameMs = 0;
    Uint64 lastUpdateTicks = 0;
};