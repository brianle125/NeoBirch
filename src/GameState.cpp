#include "GameState.h"

GameState::GameState() : state(Playing) {}

GameState::State GameState::current() const {
    return state;
}

bool GameState::isPaused() const {
    return state == Paused;
}

bool GameState::canUpdate() const {
    return state == Playing;
}

bool GameState::end() {
    if(state == GameOver) {
        return false;
    }
    state = GameOver;
    return true;
}

bool GameState::play() {
    if(state != Paused) {
        return false;
    }
    state = Playing;
    return true;
}


bool GameState::pause() {
    if(state == Paused || state == GameOver) {
        return false;
    }
    state = Paused;
    return true;
}

bool GameState::restart() {
    if(state != GameOver) {
        return false;
    }
    state = Playing;
    return true;
}