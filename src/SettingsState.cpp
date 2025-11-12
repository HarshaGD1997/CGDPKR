#include "SettingsState.hpp"
#include <SDL3/SDL.h>
#include "Game.hpp"
#include <iostream>
#include <string>
#include "MenuState.hpp"

SettingsState::SettingsState(SDL_Window* window, SDL_Renderer* renderer, Game* game)
    : window(window), renderer(renderer), game(game) {

        font = game->sharedFont;
        SDL_GetWindowSize(window, &width, &height);

        createItem(width, height);
        SDL_Surface* surface = IMG_Load("../assets/back_button.png");
        if(!surface){
            std::cerr << "Error with BackButton Surface creation" << std::endl;
        }
        origW = surface->w;
        origH = surface ->h;
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
        SDL_DestroySurface(surface);


        updateBackButtonRect();
}

SettingsState::~SettingsState() {
    for(auto p: items){
        delete p;
    }
    items.clear();

    if(texture){
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

  
}

void SettingsState::updateBackButtonRect(){
    SDL_GetWindowSize(window, &width, &height);

    float scaleFactor = width * 0.1f / origW;
    rect.w = origW * scaleFactor;
    rect.h = origH * scaleFactor;

    rect.x = 20;
    rect.y = height - rect.h - 20;
}

void SettingsState::createItem(int width, int height){
    for(auto p: items){
        delete p;
    }
    items.clear();

    int x = width/2, yStart = height/2, gap = 80;
    items.push_back(new MenuItem("Play", x, yStart + 0 * gap, font, renderer));

}

void SettingsState::handleEvents(SDL_Event& event) {
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT)
    {
        int mx = event.button.x;
        int my = event.button.y;

        if (isMouseOver(mx, my))
        {
            game->changeState(new MenuState(window, renderer, game));
          
        }
    }

    if (event.type == SDL_EVENT_MOUSE_MOTION)
    {
        int mx = event.motion.x;
        int my = event.motion.y;

        for (int i = 0; i < (int)items.size(); i++)
        {
            if (items[i]->isMouseOver(mx, my))
                selectedIndex = i;
        }

        isBackButtonHovered = isMouseOver(mx,my);
    }

    if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        SDL_GetWindowSize(window, &width, &height);

        int x = width / 2;
        int yStart = height / 2;
        int gap = 80;

        for (int i = 0; i < (int)items.size(); ++i) {
            items[i]->setPosition((float)x, (float)yStart + i * gap);
        }

        updateBackButtonRect();
    }

}
void SettingsState::update() {}

bool SettingsState::isMouseOver(int mx, int my) {
	return (mx >= rect.x && mx <= rect.x + rect.w && my >= rect.y && my <= rect.y + rect.h);

}

void SettingsState::render(SDL_Renderer*) {
    SDL_SetRenderDrawColor(renderer, 50,1,2,255);
    SDL_RenderClear(renderer);


    for(int i=0; i < static_cast<int>(items.size()); ++i){
        items[i]->render(renderer, i == selectedIndex);
    }


    static bool prevHoverState = false;
    if (isBackButtonHovered != prevHoverState) {
        SDL_SetTextureAlphaMod(texture, isBackButtonHovered ? 220 : 100);
        prevHoverState = isBackButtonHovered;
    }

    SDL_RenderTexture(renderer, texture, NULL, &rect);

    SDL_RenderPresent(renderer);

}
