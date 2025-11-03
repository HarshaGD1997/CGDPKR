#include "Game.hpp"
#include <iostream>

Game::Game() : running(false), window(nullptr), renderer(nullptr) {}

Game::~Game() {}

bool Game::init(const std::string& title, int width, int height) {

	if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
		std::cerr << "Game initialization failed " << SDL_GetError();
		return false;
	}	

	window = SDL_CreateWindow(title.c_str(), width, height, 0);
	if(!window){
		std::cerr << "Window creation failed" << std::endl;
		return false;	
	}

	renderer = SDL_CreateRenderer(window, nullptr);
	if(!renderer){
		std::cerr << "Renderer failed" << std::endl;
		return false;
	}

	running = true;
	return true;

}


void Game::run() {

	while(running){
		handleEvents();
		update();
		render();
	}

}

void Game::handleEvents(){
	SDL_Event event;
	while(SDL_PollEvent(&event)){
		if(event.type == SDL_EVENT_QUIT) {
			running = false;
		}
	}

}


void Game::update(){

}


void Game::render() {
	
	SDL_SetRenderDrawColor(renderer, 0, 100, 9, 255);
	SDL_RenderClear(renderer);
	SDL_RenderPresent(renderer);
	
}

void Game::clean(){
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
