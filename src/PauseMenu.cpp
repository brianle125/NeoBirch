#include "PauseMenu.h"
#include "Logger.h"
#include "Config.h"
#include "AudioMixer.h"

#include <algorithm>
#include <utility>

namespace {
constexpr int MENU_X = Config::WINDOW_WIDTH / 2 - 100;
constexpr int MENU_Y = 270;
constexpr int MENU_ROW_HEIGHT = 50;
constexpr int BAR_LABEL_GAP = 100;
constexpr int BAR_WIDTH = 160;
}

PauseMenu::PauseMenu(std::function<void(int)> onVolumeChanged) {
	rootMenu.name = "root";
	rootMenu.children.emplace_back(
		ButtonWidget{MENU_X, MENU_Y, "resume", "Resume"});

	auto optionsMenu = std::make_unique<MenuWidget>();
		optionsMenu->x = MENU_X;
		optionsMenu->y = MENU_Y + MENU_ROW_HEIGHT;
	optionsMenu->name = "options";
	optionsMenu->label = "Options";
	
	// Nested menu widgets for "Options"
	optionsMenu->children.emplace_back(SelectWidget{
		MENU_X, MENU_Y, 0, {"Normal", "Hard"}, "Difficulty"
	});
	optionsMenu->children.emplace_back(SliderWidget{
		MENU_X, MENU_Y + MENU_ROW_HEIGHT, BAR_WIDTH, 16,
		DEFAULT_VOLUME, 5, 0, 100, "Volume",
		std::move(onVolumeChanged)});
	optionsMenu->children.emplace_back(ButtonWidget{
	MENU_X, MENU_Y + MENU_ROW_HEIGHT * 2, "back", "Back"});

		
	rootMenu.children.emplace_back(std::move(optionsMenu));
	rootMenu.children.emplace_back(ButtonWidget{
		MENU_X, MENU_Y + MENU_ROW_HEIGHT * 2, "quit", "Quit"});
	reset();
}

PauseMenuAction PauseMenu::handleEvent(const SDL_Event& event) {
	if (event.type == SDL_EVENT_KEY_DOWN) {
		if (event.key.repeat != 0) {
			return PauseMenuAction::None;
		}

		switch (event.key.key) {
		case SDLK_UP:
			navigateSelection(Select::Up);
			break;
		case SDLK_DOWN:
			navigateSelection(Select::Down);
			break;
		case SDLK_LEFT:
			adjustSelection(-1);
			break;
		case SDLK_RIGHT:
			adjustSelection(1);
			break;
		case SDLK_RETURN:
		case SDLK_KP_ENTER:
			return chooseSelection();
		case SDLK_ESCAPE:
			if (menuStack.size() > 1) {
				goBack();
			} else {
				return PauseMenuAction::Resume;
			}
			break;
		default:
			break;
		}
	} else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
		switch (event.gbutton.button) {
		case SDL_GAMEPAD_BUTTON_DPAD_UP:
			navigateSelection(Select::Up);
			break;
		case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
			navigateSelection(Select::Down);
			break;
		case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
			adjustSelection(-1);
			break;
		case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
			adjustSelection(1);
			break;
		case SDL_GAMEPAD_BUTTON_SOUTH:
		case SDL_GAMEPAD_BUTTON_START:
			return chooseSelection();
		case SDL_GAMEPAD_BUTTON_EAST:
			if (menuStack.size() > 1) {
				goBack();
			} else {
				return PauseMenuAction::Resume;
			}
			break;
		default:
			break;
		}
	}

	return PauseMenuAction::None;
}

void PauseMenu::render(SDL_Renderer* renderer, TTF_Font* menuFont) {
	SDL_FRect overlay = { 0.0f, 0.0f, static_cast<float>(Config::WINDOW_WIDTH),
	                      static_cast<float>(Config::WINDOW_HEIGHT) };
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 100);
	SDL_RenderFillRect(renderer, &overlay);

	const MenuWidget& menu = *menuStack.back();
	const size_t selectedIndex = selectionIndices.back();
	for (size_t i = 0; i < menu.children.size(); ++i) {
		renderWidget(menu.children[i], i == selectedIndex, renderer, menuFont);
	}
}

void PauseMenu::renderWidget(const Widget& widget, bool selected,
                             SDL_Renderer* renderer, TTF_Font* menuFont) {
	const SDL_Color color = selected
		? SDL_Color{ 255, 255, 255, 255 }
		: SDL_Color{ 211, 211, 211, 255 };

	if (const auto* button = std::get_if<ButtonWidget>(&widget)) {
		renderButton(*button, color, renderer, menuFont);
	} else if (const auto* select = std::get_if<SelectWidget>(&widget)) {
		renderSelect(*select, color, renderer, menuFont);
	} else if (const auto* slider = std::get_if<SliderWidget>(&widget)) {
		renderSlider(*slider, color, renderer, menuFont);
	} else if (const auto* submenu =
	               std::get_if<std::unique_ptr<MenuWidget>>(&widget)) {
		renderSubmenu(**submenu, color, renderer, menuFont);
	}
}

void PauseMenu::renderText(const std::string& text, int x, int y,
                           SDL_Color color, SDL_Renderer* renderer,
                           TTF_Font* menuFont) {
	SDL_Surface* surface = TTF_RenderText_Blended(menuFont, text.c_str(), 0, color);
	if (!surface) return;

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (texture) {
		SDL_FRect destination{ static_cast<float>(x), static_cast<float>(y),
		                       static_cast<float>(surface->w),
		                       static_cast<float>(surface->h) };
		SDL_RenderTexture(renderer, texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}
	SDL_DestroySurface(surface);
}

void PauseMenu::renderButton(const ButtonWidget& button, SDL_Color color,
                             SDL_Renderer* renderer, TTF_Font* menuFont) {
	renderText(button.label, button.x, button.y, color, renderer, menuFont);
}

void PauseMenu::renderSelect(const SelectWidget& select, SDL_Color color,
                             SDL_Renderer* renderer, TTF_Font* menuFont) {
	std::string text = select.label;
	if (!select.options.empty()) {
		const size_t option = static_cast<size_t>(std::clamp(
			select.selectedValue, 0,
			static_cast<int>(select.options.size() - 1)));
		text += ": " + select.options[option];
	}
	renderText(text, select.x, select.y, color, renderer, menuFont);
}

void PauseMenu::renderSlider(const SliderWidget& slider, SDL_Color color,
                             SDL_Renderer* renderer, TTF_Font* menuFont) {
	renderText(slider.label, slider.x, slider.y, color, renderer, menuFont);
	SDL_FRect bar{ static_cast<float>(slider.x + BAR_LABEL_GAP),
	               static_cast<float>(slider.y + 5),
	               static_cast<float>(slider.w), static_cast<float>(slider.h) };
	SDL_SetRenderDrawColor(renderer, 90, 90, 90, 255);
	SDL_RenderFillRect(renderer, &bar);

	const int range = slider.maxValue - slider.minValue;
	if (range > 0) {
		SDL_FRect fill = bar;
		fill.w = bar.w * static_cast<float>(slider.value - slider.minValue) /
		         static_cast<float>(range);
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		SDL_RenderFillRect(renderer, &fill);
	}

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderRect(renderer, &bar);
}

void PauseMenu::renderSubmenu(const MenuWidget& submenu, SDL_Color color,
                              SDL_Renderer* renderer, TTF_Font* menuFont) {
	renderText(submenu.label, submenu.x, submenu.y, color, renderer, menuFont);
}

void PauseMenu::reset() {
  menuStack.assign(1, &rootMenu);
  selectionIndices.assign(1, 0);
}


void PauseMenu::navigateSelection(Select direction) {
	const size_t count = menuStack.back()->children.size();
	if (count == 0) return;
	const int selected = static_cast<int>(selectionIndices.back());
	selectionIndices.back() = static_cast<size_t>(
		(selected + direction + static_cast<int>(count)) % static_cast<int>(count));
}

void PauseMenu::adjustSelection(int direction) {
	if (menuStack.back()->children.empty()) return;

	Widget& widget = menuStack.back()->children[selectionIndices.back()];

	if (auto* slider = std::get_if<SliderWidget>(&widget)) {
		const int newValue = std::clamp(
			slider->value + direction * slider->step,
			slider->minValue, slider->maxValue);

		if (newValue == slider->value) return;

		slider->value = newValue;
		if (slider->onValueChanged) {
			slider->onValueChanged(slider->value);
		}
	} else if (auto* select = std::get_if<SelectWidget>(&widget)) {
		if (!select->options.empty()) {
			const int count = static_cast<int>(select->options.size());
			select->selectedValue =
				(select->selectedValue + direction + count) % count;
		}
	}
}

PauseMenuAction PauseMenu::chooseSelection() {
	if (menuStack.back()->children.empty()) return PauseMenuAction::None;

	Widget& widget = menuStack.back()->children[selectionIndices.back()];

	if (auto* submenu = std::get_if<std::unique_ptr<MenuWidget>>(&widget)) {
		menuStack.emplace_back(submenu->get());
		selectionIndices.emplace_back(0);
	} else if (const auto* button = std::get_if<ButtonWidget>(&widget)) {
		if (button->name == "resume") return PauseMenuAction::Resume;
		if (button->name == "quit") return PauseMenuAction::Quit;
		if (button->name == "back") goBack();
	}
	return PauseMenuAction::None;
}

void PauseMenu::goBack() {
	if (menuStack.size() > 1) {
		menuStack.pop_back();
		selectionIndices.pop_back();
	}
}