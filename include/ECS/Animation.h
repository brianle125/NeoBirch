#pragma once

struct Animation {
  Animation();
  Animation(int row, int frameCount, int frameDurationMs);

  int row = 0;
  int frameCount = 1;
  int frameDurationMs = 100;

};