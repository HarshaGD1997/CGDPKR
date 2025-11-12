#include "Game.hpp"
#include "MenuState.hpp"
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>

Game::Game() : running(false), window(nullptr), renderer(nullptr) {
	if(!TTF_Init()){
		std::cerr << "TTF init failed " << std::endl;
	}

	sharedFont = TTF_OpenFont("../assets/28DaysLater.ttf",48);
    if (!sharedFont)
    {
        std::cerr << "TTF_OpenFont Error: " <<  std::endl;
    }
}

Game::~Game() {
	if(sharedFont){
		TTF_CloseFont(sharedFont);
	}
}

bool Game::init(const std::string& title, int width, int height) {

	if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
		std::cerr << "Game initialization failed " << SDL_GetError();
		return false;
	}	

	window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_RESIZABLE);
	if(!window){
		std::cerr << "Window creation failed" << std::endl;
		return false;	
	}

	renderer = SDL_CreateRenderer(window, nullptr);
	if(!renderer){
		std::cerr << "Renderer failed" << std::endl;
		return false;
	}
	currentState = new MenuState(window,renderer, this);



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
		if(currentState){
			currentState->handleEvents(event);
		}

	}

}


void Game::update(){
	if(currentState){
		currentState->update();
	}
}


void Game::render() {
	
	SDL_SetRenderDrawColor(renderer, 0, 100, 9, 255);
	SDL_RenderClear(renderer);

	if(currentState){
		currentState->render(renderer);
	}

	SDL_RenderPresent(renderer);
	
}

void Game::changeState(State* newState){
	if(currentState){
		delete currentState;
	}
	currentState = newState;
}

void Game::quit(){
	running = false;
}

void Game::clean(){


	if(currentState){
		delete currentState;
		currentState = nullptr;
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}
