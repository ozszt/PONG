/**
 * Functions related to displaying and choosing from menu screens.
 * 
 * Author: Seerat Yasir
 * Last edited: 30-11-2023
 *  
*/

#include "menuHeader.h"

int startGame = 0;
int gameMode = 1; // 0 = singleplayer (vs AI), 1 = multiplayer 
int difficulty = 0; // 0 = easy, 1 = medium, 2 = hard

// Need to add BTN2 for back?
void displayStartScreen() {
    display_clear();

    while (startGame == 0) {  // Loop made to support going back to menu and between options play, mode and highscore
        startGame = navigateMainScreen(gameMode, difficulty);
        // if the play option is chosen, navigate returns 1 and we start playing the game.
    }
    startGame = 0;
    
    delay(500);
    playGame(gameMode, difficulty); // To do: Make sure we loop main screen after playing a game
}

int navigateMainScreen(int gameMode, int difficulty) {
    int option = 0;  

    
    while (btn1() == 0) {    
        if (btn4() == 1) {
            option++;
            option = option % 3;
            delay(220);
            display_clear();
        }

        display_string(1, 1, "Play");
        display_string(1, 13, "Modes");
        display_string(1, 23, "Highscores");

        if (option == 0) {  // Light up right option by underlining it
            display_line(1, 30, 9);
        } else if (option == 1) {  
            display_line(1, 42, 21);
        } else if (option == 2) {  
            display_line(1, 79, 31);
        }  
        
        display_update();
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
        highscore_menu();
        return 0;
    } 
}

void chooseMode(int gameMode, int difficulty) {
    while (btn1() == 0) {    

        if (btn4() == 1) {
            gameMode++;
            gameMode = gameMode % 2; //1 multi, 0 single
            delay(250);
            display_clear();
        }

        display_string(1, 1, "Gamemode: ");
        display_string(1, 12, "Two players");
        display_string(1, 23, "Player vs AI");

        if (gameMode == 0) {  // light up right option by underlining it
            display_line(1, 97, 31);
        } else if (gameMode == 1) {  
            display_line(1, 90, 20);
        }

        display_update();
    } 

    delay(500);
    display_clear();

    if (gameMode == 0)
    {   
        while (btn1() == 0) {    
            if (btn4() == 1) {
                difficulty++;
                difficulty = difficulty % 3; // May add more options
                delay(250);
                display_clear();
            }

            display_string(1, 1, "Difficulty level: ");
            display_string(1, 13, "Easy");
            display_string(64,16, "Medium");
            display_string(1, 23, "Hard");

            if (difficulty == 0) {  // light up right option by underlining it
                display_line(2, 30, 21);
            } else if (difficulty == 1) {  
                display_line(64, 115, 24);
            } else if (difficulty == 2) {
                display_line(2, 30, 31);                
            }
        }
    }
}

/* Clear display to imitate a black offline screen */
void displayEndScreen() {
    display_clear();
}

