#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

class MenuItem{
public:
	MenuItem(const std::string& text, float x, float y, TTF_Font* font, SDL_Renderer* renderer);
	~MenuItem();

	void render(SDL_Renderer* renderer, bool hightlighted);
	bool isMouseOver(int mx, int my);
	const std::string& getText() const;
	void setPosition(float newX, float newY);

private:
	std::string label;
	SDL_Texture* texture;
	SDL_FRect rect;
	TTF_Font* font;
	SDL_Renderer* renderer;

};
