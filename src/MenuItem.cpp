#include "MenuItem.hpp"
#include <iostream>


MenuItem::MenuItem(const std::string& text, float x, float y, TTF_Font* font, SDL_Renderer* renderer) : label(text), font(font), renderer(renderer) {

	SDL_Color color = {255,255,255,255};
	SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), text.size(), color);
	if(!surface){
		std::cerr << "Surface creation failed";
	}
	float w = surface->w;
	float h = surface->h;
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	rect = {x, y, w, h};

	SDL_DestroySurface(surface);

}


MenuItem::~MenuItem() {
	if(texture) {
		SDL_DestroyTexture(texture);
	}
}


void MenuItem::render(SDL_Renderer* renderer, bool highlighted){

	SDL_Color color = highlighted ? SDL_Color{255, 255, 0, 255} : SDL_Color{255, 255, 255, 255};
	SDL_Surface* surf = TTF_RenderText_Solid(font, label.c_str(), label.size(), color);

	SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
	SDL_FRect dst = rect;
	SDL_RenderTexture(renderer, tex, nullptr, &dst);
	SDL_DestroyTexture(tex);
	SDL_DestroySurface(surf);

}


bool MenuItem::isMouseOver(int mx, int my) {
	return (mx >= rect.x && mx <= rect.x + rect.w && my >= rect.y && my <= rect.y + rect.h);

}

const std::string& MenuItem::getText() const {
	return label;
}

