#include "ECS/InputHandler.h"

void InputHandler::init() {
	transform = &entity->getComponent<TransformComponent>();
	animation = &entity->getComponent<AnimatorComponent>();
}

void InputHandler::update() {
	if (transform->velocity.x == 0.0f && transform->velocity.y == 0.0f) {
		animation->playAnimation("Idle");
	} else {
		animation->playAnimation("Walk");
	}
}
