#pragma once
#include "State.hpp"
#include "Game.hpp"
#include <SDL3/SDL.h>

class SettingsState : public State {
public:
    SettingsState(SDL_Renderer* renderer, Game* game);  // ✅ MUST MATCH
    ~SettingsState();

    void handleEvents(SDL_Event& event) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;

private:
    Game* game;
    SDL_Renderer* renderer;
};
