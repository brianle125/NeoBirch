#include <SDL3/SDL.h>
#include "gtest/gtest.h"
#include "Logger.h"

int main(int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD |
                  SDL_INIT_EVENTS)) {
      Logger::Error("FATAL: Cannot init SDL: ", SDL_GetError());
      return -1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();  // Store the results in a variable

    SDL_Quit();  // Quit SDL properly
    return result;  // Return the result, as required by google test
}