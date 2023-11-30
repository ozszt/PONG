#include <stdint.h>
#include <pic32mx.h> 

void playGame(int* gameMode, int* difficulty);
void displayStartScreen(void);
int navigateMainScreen(int* gameMode, int *difficulty);
void chooseMode(int* gameMode, int* difficulty);
void displayEndScreen(void);
