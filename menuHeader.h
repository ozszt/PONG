#include <stdint.h>
#include <pic32mx.h> 


int startGame;
int gameMode; // 0 = singleplayer (vs AI), 1 = multiplayer 
int difficulty; // 0 = easy, 1 = medium, 2 = hard

void displayStartScreen(void);
int navigateMainScreen(int gameMode, int difficulty);
void chooseMode(int gameMode, int difficulty);
void playGame(int gameMode, int difficulty);
void displayEndScreen(void);
