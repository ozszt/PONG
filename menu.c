/***
 * menu.c
 * Functions related to displaying and choosing from menu screens.
 *  
*/

#include "menuHeader.h"

// -------------------------------


// Put this code in relevant section
void playGame(int* gameMode, int* difficulty) {
    if (*gameMode == 0) {
        singleplayerGame(*difficulty);
    } else if (*gameMode == 1) {
        multiplayerGame();
    }
}


//-----------------------------------
volatile int playGame = 0;
volatile int gameMode = 1; // 0 = singleplayer (vs AI), 1 = multiplayer 
volatile int difficulty = 0; // 0 = easy, 1 = medium, 2 = hard

// Need to add BTN2 for back?
void displayStartScreen() {
    volatile int* playGamePtr = &playGame; // make this an int
    volatile int* gameModePtr = &gameMode;
    volatile int* difficultyPtr = &difficulty;

    while (*playGamePtr == 0) {  // Loop made to support going back to menu and between options play, mode and highscore
        *playGamePtr = navigateMainScreen(gameModePtr, difficultyPtr);
        // if the play option is chosen, navigate returns 1 and we start playing the game.
    }

    delay(500);
    playGame(gameModePtr, difficultyPtr); // To do: Make sure we loop main screen after playing a game
}

int navigateMainScreen(int* gameMode, int *difficulty) {
    int option = 0;  // Make option volatile
    volatile char* btn1ptr = (volatile char*) &btn1;    // Select option
    volatile char* btn4ptr = (volatile char*) &btn4;    // Navigate options

    while (*btn1ptr == 0) {    
        if (*btn4ptr == 1) {
            option++;
            option = option % 3;
            display_clear();
        }

        display_string(2, 11, "Play");
        display_string(6, 11, "Mode");
        display_string(10, 11, "Highscores");

        if (option == 0) {  // Light up right option by underlining it
            display_string(2, 19, "____");
        } else if (option == 1) {  
            display_string(6, 19, "____");
        } else if (option == 2) {  
            display_string(10, 19, "__________");
        }
    }
    
    if (option == 0) {
        delay(200);
        display_clear();
        return 1;
    } else if (option == 1) {
        delay(200);
        display_clear();
        chooseMode(gameMode, difficulty);
        return 0;
    } else if (option == 2) {
        delay(200);
        display_clear();
        viewLeaderboard();
        return 0;
    }
}

void chooseMode(int* gameMode, int* difficulty) {
    volatile char* btn1ptr = (volatile char*) &btn1;
    volatile char* btn4ptr = (volatile char*) &btn4;

    while (*btn1ptr == 0) {    
        if (*btn4ptr == 1) {
            (*gameMode)++;
            *gameMode = *gameMode % 2;
            display_clear();
        }

        display_string(2, 11, "Game Mode: ");
        display_string(50, 11, "Two players");
        display_string(100, 11, "Player vs AI");

        if (*gameMode == 0) {  // light up right option by underlining it
            display_string(50, 19, "___________");
        } else if (*gameMode == 1) {  
            display_string(100, 19, "____________");
        }
    } 

    delay(500);
    *btn1ptr = 0; // force btn1 to be 0 so next loop can be executed

    while (*btn1ptr == 0) {    
        if (*btn4ptr == 1) {
            (*difficulty)++;
            *difficulty = *difficulty % 3; // May add more options
            display_clear();
        }

        display_string(2, 11, "Difficulty level: ");
        display_string(50, 11, "Easy");
        display_string(75, 11, "Medium");
        display_string(100, 11, "Hard");

        if (*difficulty == 0) {  // light up right option by underlining it
            display_string(50, 19, "____");
        } else if (*difficulty == 1) {  
            display_string(75, 19, "______");
        } else if (*difficulty == 2) {
            display_string(100, 19, "____");                
        }
    }
}

/* Clear display to imitate a black offline screen */
void displayEndScreen() {
    display_clear();
    display_update();
}

