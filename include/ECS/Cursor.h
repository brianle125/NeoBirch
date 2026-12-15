#ifndef CURSOR_H
#define CURSOR_H

#include "ECS.h"
#include "TransformComponent.h"
#include "TextureManager.h"
#include "Vector2D.h"
#include "Config.h"

#include <numbers>

class GamepadController;

class Cursor : public Component {
public:
    void init() override;
    void update() override;
    void draw() override;

    Vector2D getCursorPosition();
private:
    TransformComponent* transform;
    GamepadController* gamepad;
    Vector2D pos;
    SDL_Texture* texture;
    float lastMouseX = 0.0f;
    float lastMouseY = 0.0f;
    bool initializedMousePosition = false;
    bool aimingFromGamepad = false;
    bool gamepadWasAiming = false;
};

#endif