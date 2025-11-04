#pragma once
#include <SDL3/SDL.h>

class State{
public:
	virtual ~State(){}
	virtual void handleEvents(SDL_Event& events) = 0;
	virtual void update() = 0;
	virtual void render(SDL_Renderer* renderer) = 0;
};


