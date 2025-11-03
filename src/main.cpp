#include "Game.hpp"

int main(void){
	
	Game game;
	if(game.init("Poker Game", 800, 600)){
		game.run();
	}
	
	game.clean();

	return 0;
}
