#pragma once
#include <SDL3/SDL.h>
#include <string>

class Game{
public:
	Game();
	~Game();

	bool init(const std::string& title, int width, int height);
	void run();
	void clean();

private:
	bool running;
	SDL_Window* window;
	SDL_Renderer* renderer;

	void handleEvents();
	void update();
	void render();

};
