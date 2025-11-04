#pragma once
#include "State.hpp"
#include "Game.hpp"
#include <SDL3/SDL.h>

class PlayState : public State {
public:
    PlayState(SDL_Renderer* renderer, Game* game);  // ✅ MUST MATCH
    ~PlayState();

    void handleEvents(SDL_Event& event) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;

private:
    Game* game;
    SDL_Renderer* renderer;
};
