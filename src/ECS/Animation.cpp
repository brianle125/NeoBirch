#include "ECS/Animation.h"

Animation::Animation() = default;

Animation::Animation(int row, int frameCount, int frameDurationMs)
    : row(row), frameCount(frameCount), frameDurationMs(frameDurationMs) {}