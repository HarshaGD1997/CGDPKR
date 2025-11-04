#pragma once
#include "State.hpp"
#include "Game.hpp"
#include "MenuItem.hpp"
#include <SDL3_ttf/SDL_ttf.h>   
#include <vector>

class MenuState : public State {
public:
    MenuState(SDL_Renderer* renderer, Game* game);
    ~MenuState();

    void handleEvents(SDL_Event& event) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;

private:
    SDL_Renderer* renderer;   
    Game* game;
    std::vector<MenuItem*> items;
    int selectedIndex;
    TTF_Font* font;
};
