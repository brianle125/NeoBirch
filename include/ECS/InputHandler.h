#pragma once

#include "AnimatorComponent.h"
#include "ECS.h"
#include "TransformComponent.h"
#include "KeyboardController.h"
#include "GamepadController.h"

class InputHandler : public Component {
public:
	void init() override;
	void update() override;

private:
	TransformComponent *transform;
	AnimatorComponent *animation;
	KeyboardController *keyboard;
	GamepadController *gamepad;
};
