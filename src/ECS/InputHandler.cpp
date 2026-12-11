#include "ECS/InputHandler.h"

void InputHandler::init() {
	transform = &entity->getComponent<TransformComponent>();
	animation = &entity->getComponent<AnimatorComponent>();
	keyboard = &entity->getComponent<KeyboardController>();
	gamepad = &entity->getComponent<GamepadController>();
}

void InputHandler::update() {
	Vector2D gamepadVelocity = gamepad->getMovementVelocity();
	Vector2D keyboardVelocity = keyboard->getMovementVelocity();

	transform->velocity = (gamepadVelocity == Vector2D(0.0f, 0.0f))
		? keyboardVelocity
		: gamepadVelocity;

	if (transform->velocity.x == 0.0f && transform->velocity.y == 0.0f) {
		animation->playAnimation("Idle");
	} else {
		animation->playAnimation("Walk");
	}
}
