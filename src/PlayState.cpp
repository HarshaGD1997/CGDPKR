#include "PlayState.hpp"

PlayState::PlayState(SDL_Renderer* renderer, Game* game)
    : renderer(renderer), game(game) {
}

PlayState::~PlayState() {}

void PlayState::handleEvents(SDL_Event&) {}
void PlayState::update() {}
void PlayState::render(SDL_Renderer*) {}
