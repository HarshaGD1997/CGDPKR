#include "SettingsState.hpp"
#include <SDL3/SDL.h>

#include <iostream>
#include <string>

SettingsState::SettingsState(SDL_Renderer* renderer, Game* game)
    : renderer(renderer), game(game) {




}

SettingsState::~SettingsState() {}

void SettingsState::handleEvents(SDL_Event&) {}
void SettingsState::update() {}
void SettingsState::render(SDL_Renderer*) {
    SDL_SetRenderDrawColor(renderer, 25,10,10,255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);

}
