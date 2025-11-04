#pragma once
#include "State.hpp"
#include <SDL3/SDL.h>
#include <string>


class Game{
public:
	Game();
	~Game();

	bool init(const std::string& title, int width, int height);
	void run();
	void clean();
	void changeState(State* newState);
	void quit();

	SDL_Renderer* getRenderer() const {return renderer; }

private:
	bool running;
	SDL_Window* window;
	SDL_Renderer* renderer;
	State* currentState;
	

	void handleEvents();
	void update();
	void render();

};
