#include "process.h"
#include "stdio.h"


int main() {
	printf("You into my Axiom sheat! Welcome!\n");
	printf("Initialize your game...\n");

	game_process_t game = { 0 };

	if (!init_game_process(&game, L"ReadyOrNotSteam-Win64-Shipping.exe")) {
		printf("Error with initialize the game. Did you open the game?\n");
		return 1;
	}

	printf("Game success initialized!");
	while (0);

	return 0;
}