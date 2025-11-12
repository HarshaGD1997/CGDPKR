#pragma once
#include "State.hpp"
#include "Game.hpp"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "MenuItem.hpp"
#include <vector>
#include <SDL3_image/SDL_image.h>

class SettingsState : public State {
public:
    SettingsState(SDL_Window* window, SDL_Renderer* renderer, Game* game);  
    ~SettingsState();

    void handleEvents(SDL_Event& event) override;
    void update() override;
    void render(SDL_Renderer* renderer) override;

private:
    bool isMouseOver(int mx, int my);
    void updateBackButtonRect();
    void createItem(int width, int height);
    int width, height;
    std::vector<MenuItem*> items;
    SDL_Window* window;
    Game* game;
    SDL_Renderer* renderer;
    TTF_Font* font;
    SDL_Texture* texture;
    SDL_FRect rect;
    float origW, origH;
    int selectedIndex;
    bool isBackButtonHovered = false;
};
