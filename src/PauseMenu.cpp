#include "PauseMenu.h"
#include "Config.h"

PauseMenu::PauseMenu() : root() {
	root.children.emplace_back("Resume", PauseMenuAction::Resume);

	PauseMenuNode& settings = root.children.emplace_back("Settings");
	settings.children.emplace_back("Volume");

	root.children.emplace_back("Quit", PauseMenuAction::Quit);
}

PauseMenuAction PauseMenu::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_KEYDOWN) {
		if (event.key.repeat != 0) {
			return PauseMenuAction::None;
		}

		switch (event.key.keysym.sym) {
		case SDLK_UP:
			moveSelection(Select::Up);
			break;
		case SDLK_DOWN:
			moveSelection(Select::Down);
			break;
		case SDLK_ESCAPE:
		case SDLK_BACKSPACE:
			goBack();
			break;
		case SDLK_RETURN:
		case SDLK_KP_ENTER: {
			PauseMenuNode& node = selectedNode();
			if (!node.children.empty()) {
				menuPath.push_back(activeMenu().selectedIndex);
				return PauseMenuAction::None;
			}
			return node.action;
		}
		default:
			break;
		}
	} else if (event.type == SDL_CONTROLLERBUTTONDOWN) {
		switch (event.cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			moveSelection(Select::Up);
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			moveSelection(Select::Down);
			break;
		case SDL_CONTROLLER_BUTTON_B:
			goBack();
			break;
		case SDL_CONTROLLER_BUTTON_START: {
			PauseMenuNode& node = selectedNode();
			if (!node.children.empty()) {
				menuPath.push_back(activeMenu().selectedIndex);
				return PauseMenuAction::None;
			}
			return node.action;
		}
		default:
			break;
		}
	}

	return PauseMenuAction::None;
}

PauseMenuNode& PauseMenu::rootMenu() {
	return root;
}

PauseMenuNode& PauseMenu::activeMenu() {
	PauseMenuNode* node = &root;
	for (size_t childIndex : menuPath) {
		if (childIndex >= node->children.size()) {
			return root;
		}
		node = &node->children[childIndex];
	}
	return *node;
}

PauseMenuNode& PauseMenu::selectedNode() {
	PauseMenuNode& menu = activeMenu();
	if (menu.children.empty()) {
		return menu;
	}
	menu.selectedIndex %= menu.children.size();
	return menu.children[menu.selectedIndex];
}

void PauseMenu::render(SDL_Renderer* renderer, TTF_Font* menuFont) {
	SDL_Rect overlay = {0, 0, Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT};
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 100);
	SDL_RenderFillRect(renderer, &overlay);

	PauseMenuNode& menu = activeMenu();
	for (size_t i = 0; i < menu.children.size(); i++) {
		const PauseMenuNode& node = menu.children[i];
		SDL_Color color = i == menu.selectedIndex
			? SDL_Color(255, 255, 255, 255)
			: SDL_Color(211, 211, 211, 211);

		SDL_Surface* surface = TTF_RenderText_Blended(menuFont, node.label.c_str(), color);
		if (!surface) {
			continue;
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
		if (texture) {
			SDL_Rect destination = {0, 300 + static_cast<int>(i) * 50, 0, 0};
			SDL_QueryTexture(texture, nullptr, nullptr, &destination.w, &destination.h);
			destination.x = (Config::WINDOW_WIDTH - destination.w) / 2;
			SDL_RenderCopy(renderer, texture, nullptr, &destination);
			SDL_DestroyTexture(texture);
		}

		SDL_FreeSurface(surface);
	}
}

void PauseMenu::reset() {
	menuPath.clear();
	resetSelection(root);
}

void PauseMenu::resetSelection(PauseMenuNode& node) {
	node.selectedIndex = 0;
	for (PauseMenuNode& child : node.children) {
		resetSelection(child);
	}
}

bool PauseMenu::goBack() {
	if (menuPath.empty()) {
		return false;
	}
	menuPath.pop_back();
	return true;
}

void PauseMenu::moveSelection(Select direction) {
	PauseMenuNode& menu = activeMenu();
	if (menu.children.empty()) {
		return;
	}

	const size_t optionCount = menu.children.size();
	if (direction == Select::Up) {
		menu.selectedIndex = menu.selectedIndex == 0
			? optionCount - 1
			: menu.selectedIndex - 1;
	} else {
		menu.selectedIndex = (menu.selectedIndex + 1) % optionCount;
	}
}