#pragma once

#include "AnimatorComponent.h"
#include "ECS.h"
#include "TransformComponent.h"

class InputHandler : public Component {
public:
	void init() override;
	void update() override;

private:
	TransformComponent *transform;
	AnimatorComponent *animation;
};
