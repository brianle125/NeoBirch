#include "PauseMenu.h"
#include "Logger.h"

PauseMenu::PauseMenu() : selectedIndex(0) {}

PauseMenuAction PauseMenu::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_KEYDOWN) {
		if (event.key.repeat != 0) {
			return PauseMenuAction::None;
		}

		switch (event.key.keysym.sym) {
		case SDLK_UP:
			moveSelection(-1);
			break;
		case SDLK_DOWN:
			moveSelection(1);
			break;
		case SDLK_RETURN:
		case SDLK_KP_ENTER:
			return selectedIndex == 0 ? PauseMenuAction::Resume : PauseMenuAction::Quit;
		default:
			break;
		}
	} else if (event.type == SDL_CONTROLLERBUTTONDOWN) {
		switch (event.cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			moveSelection(-1);
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			moveSelection(1);
			break;
		case SDL_CONTROLLER_BUTTON_START:
			return selectedIndex == 0 ? PauseMenuAction::Resume : PauseMenuAction::Quit;
		default:
			break;
		}
	}

	return PauseMenuAction::None;
}

void PauseMenu::render(SDL_Renderer* renderer) {

}

void PauseMenu::reset() { selectedIndex = 0; }

void PauseMenu::moveSelection(int direction) {
	selectedIndex = (selectedIndex + direction + MenuOptions) % MenuOptions;
}