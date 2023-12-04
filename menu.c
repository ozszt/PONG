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
    while (playGame == 0) {  // Loop made to support going back to menu and between options play, mode and highscore
        startGame = navigateMainScreen(gameMode, difficulty);
        // if the play option is chosen, navigate returns 1 and we start playing the game.
    }

    delay(500);
    playGame(gameMode, difficulty); // To do: Make sure we loop main screen after playing a game
}

int navigateMainScreen(int gameMode, int difficulty) {
    int option = 0;  


    while (btn1() == 0) {    
        if (btn4() == 1) {
            option++;
            option = option % 3;
            display_clear();
            delay(220);
        }

        display_string(1, 1, "Play");
        display_string(1, 13, "Modes");
        display_string(1, 23, "Highscores");

        /* TODO: Remove line */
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
        //viewLeaderboard();
        return 0;
    } 
}

void chooseMode(int gameMode, int difficulty) {
    while (btn1() == 0) {    

        if (btn4() == 1) {
            gameMode++;
            gameMode = gameMode % 2;
            display_clear();
            delay(250);
        }

        display_string(1, 1, "Gamemode: ");
        display_string(1, 12, "Two players");
        display_string(1, 23, "Player vs AI");

        if (gameMode == 0) {  // light up right option by underlining it
            display_line(1, 90, 20);
        } else if (gameMode == 1) {  
            display_line(1, 97, 31);
        }

        display_update();
    } 

    delay(500);
    display_clear();

    if (gameMode == 1)
    {
        
    }
    
    //btn1() = 0; // force btn1 to be 0 so next loop can be executed

    while (btn1() == 0) {    
        if (btn4() == 1) {
            difficulty++;
            difficulty = difficulty % 3; // May add more options
            display_clear();
        }

        display_string(2, 11, "Difficulty level: ");
        display_string(50, 11, "Easy");
        display_string(75, 11, "Medium");
        display_string(100, 11, "Hard");

        if (difficulty == 0) {  // light up right option by underlining it
            display_string(50, 19, "____");
        } else if (difficulty == 1) {  
            display_string(75, 19, "______");
        } else if (difficulty == 2) {
            display_string(100, 19, "____");                
        }

        display_update();
    }
}

/* Clear display to imitate a black offline screen */
void displayEndScreen() {
    display_clear();
}

