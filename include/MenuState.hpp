#pragma once
#include "State.hpp"
#include "Game.hpp"
#include "MenuItem.hpp"
#include <SDL3_ttf/SDL_ttf.h>   
#include <vector>

class MenuState : public State {
public:
    MenuState(SDL_Window* window, SDL_Renderer* renderer, Game* game);
    ~MenuState();

    void handleEvents(SDL_Event& event) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;

private:
    int height, width;
    SDL_Window* window;
    SDL_Renderer* renderer;   
    Game* game;
    TTF_Font* font;
    std::vector<MenuItem*> items;
    int selectedIndex;
    void createItem(int width, int height);
};
