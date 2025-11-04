#include "SettingsState.hpp"

SettingsState::SettingsState(SDL_Renderer* renderer, Game* game)
    : renderer(renderer), game(game) {
}

SettingsState::~SettingsState() {}

void SettingsState::handleEvents(SDL_Event&) {}
void SettingsState::update() {}
void SettingsState::render(SDL_Renderer*) {}
