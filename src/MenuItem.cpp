#include "MenuItem.hpp"
#include <iostream>


MenuItem::MenuItem(const std::string& text, float x, float y, TTF_Font* font, SDL_Renderer* renderer) : label(text), font(font), renderer(renderer) {

	SDL_Color color = {255,255,255,255};
	SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), 0, color);
	if(!surface){
		std::cerr << "Surface creation failed";
	}
	
	float w = surface->w;
	float h = surface->h;

	rect = {x, y, w, h};
	texture = SDL_CreateTextureFromSurface(renderer, surface);

	SDL_DestroySurface(surface);

}


MenuItem::~MenuItem() {
	if(texture) {
		SDL_DestroyTexture(texture);
	}
}

void MenuItem::setPosition(float newX, float newY){
	rect.x = newX - rect.w/2;
	rect.y = newY;
}

void MenuItem::render(SDL_Renderer* renderer, bool highlighted) {
    if (!texture) return;

    if (highlighted)
        SDL_SetTextureColorMod(texture, 255, 255, 0);  // yellow
    else
        SDL_SetTextureColorMod(texture, 255, 255, 255); // white

    SDL_RenderTexture(renderer, texture, nullptr, &rect);
}



bool MenuItem::isMouseOver(int mx, int my) {
	return (mx >= rect.x && mx <= rect.x + rect.w && my >= rect.y && my <= rect.y + rect.h);

}

const std::string& MenuItem::getText() const {
	return label;
}

