#pragma once

struct Animation {
  Animation(int row, int frameCount, int frameDurationMs);

  int row;
  int frameCount;
  int frameDurationMs;

};