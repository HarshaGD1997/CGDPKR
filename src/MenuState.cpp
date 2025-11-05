#include "MenuState.hpp"
#include "PlayState.hpp"
#include "SettingsState.hpp"
#include "Game.hpp"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>

MenuState::MenuState(SDL_Window* window, SDL_Renderer* renderer, Game* game)
    : renderer(renderer), game(game), selectedIndex(0), window(window)
{
   if (!TTF_Init())
	{
    	std::cerr << "TTF Init Error: " << std::endl;
	}


    font = TTF_OpenFont("../assets/28DaysLater.ttf", 48);

    if (!font)
    {
        std::cerr << "TTF_OpenFont Error: " <<  std::endl;
    }

    SDL_GetWindowSize(window, &width, &height);
    createItem(width,height);

    
}

MenuState::~MenuState()
{
    for (auto p : items)
        delete p;

    if (font)
        TTF_CloseFont(font);
}

void MenuState::createItem(int width, int height){

    for(auto p : items){
        delete p;
    }
    items.clear();

    int x = width/2, yStart = height/2, gap = 80;
    items.push_back(new MenuItem("Play", x, yStart + 0 * gap, font, renderer));
    items.push_back(new MenuItem("Settings", x, yStart + 1 * gap, font, renderer));
    items.push_back(new MenuItem("Exit", x, yStart + 2 * gap, font, renderer));
}

void MenuState::handleEvents(SDL_Event& event)
{
    if (event.type == SDL_EVENT_MOUSE_MOTION)
    {
        int mx = event.motion.x;
        int my = event.motion.y;

        for (int i = 0; i < (int)items.size(); i++)
        {
            if (items[i]->isMouseOver(mx, my))
                selectedIndex = i;
        }
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT)
    {
        const std::string& sel = items[selectedIndex]->getText();
        
        if (sel == "Play")
        {
            game->changeState(new PlayState(renderer, game));
        }
        else if (sel == "Settings")
        {
            game->changeState(new SettingsState(renderer, game));
        }
        else if (sel == "Exit")
        {
            game->quit();
        }
    }

    if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        SDL_GetWindowSize(window, &width, &height);

        int x = width / 2;
        int yStart = height / 2;
        int gap = 80;

        for (int i = 0; i < (int)items.size(); ++i) {
            items[i]->setPosition((float)x, (float)yStart + i * gap);
        }
    }

    
    /*else if (event.type == SDL_EVENT_KEY_DOWN)
    {
        SDL_Keycode key = event.key.scancode;

        if (key == SDLK_UP)
            selectedIndex = (selectedIndex - 1 + items.size()) % items.size();

        else if (key == SDLK_DOWN)
            selectedIndex = (selectedIndex + 1) % items.size();

        else if (key == SDLK_RETURN)
        {
            const std::string& sel = items[selectedIndex]->getText();

            if (sel == "Play")
                game->changeState(new PlayState(renderer, game));
            else if (sel == "Settings")
                game->changeState(new SettingsState(renderer, game));
            else if (sel == "Exit")
                game->quit();
        }
    }*/
}

void MenuState::update()
{
    // For future animations
}

void MenuState::render(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    for (int i = 0; i < (int)items.size(); ++i)
    {
        items[i]->render(renderer, i == selectedIndex);
    }

    SDL_RenderPresent(renderer);
}
