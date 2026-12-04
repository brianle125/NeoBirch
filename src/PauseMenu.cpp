#include "PauseMenu.h"
#include "Logger.h"
#include "AssetManager.h"
#include "Game.h"
#include "Config.h"
#include "AudioMixer.h"

#include "SDL_ttf.h"

PauseMenu::PauseMenu() : selectedIndex(0) {
	widgets.emplace_back(Config::WINDOW_WIDTH/2-40,300,"resume", "Resume");
	widgets.emplace_back(Config::WINDOW_WIDTH/2-40,350,"quit", "Quit");

	currentWidget = &widgets[0];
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
		case SDLK_RETURN:
		case SDLK_KP_ENTER:
			return selectedIndex == 0 ? PauseMenuAction::Resume : PauseMenuAction::Quit;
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
		case SDL_CONTROLLER_BUTTON_START:
			return selectedIndex == 0 ? PauseMenuAction::Resume : PauseMenuAction::Quit;
		default:
			break;
		}
	}

	return PauseMenuAction::None;
}

void PauseMenu::render(SDL_Renderer* renderer) {
	TTF_Font* menuFont = Game::assets->GetFont(FontId::m5x7);

	SDL_Rect overlay = { 0, 0, Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT};
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 100);
	SDL_RenderFillRect(renderer, &overlay);

	for (size_t i = 0; i < widgets.size(); i++) {
		const Widget& widget = widgets[i];

		SDL_Color c = i == selectedIndex 
			? SDL_Color(255,255,255,255)
			: SDL_Color(211,211,211,211);

		SDL_Surface* surf = TTF_RenderText_Blended(menuFont, widget.label.c_str(), c);
		if(!surf) continue;

		SDL_Texture* texture =
            SDL_CreateTextureFromSurface(renderer, surf);

        SDL_Rect destination = {widget.x, widget.y, 0, 0};
        if (texture) {
            SDL_QueryTexture(texture, nullptr, nullptr,
                             &destination.w, &destination.h);
            SDL_RenderCopy(renderer, texture, nullptr, &destination);
            SDL_DestroyTexture(texture);
        }

        SDL_FreeSurface(surf);

	}
}

void PauseMenu::reset() { selectedIndex = 0; }


void PauseMenu::moveSelection(Select direction) {
	selectedIndex = (selectedIndex + direction + MenuOptions) % MenuOptions;

	currentWidget = &widgets[selectedIndex];
}