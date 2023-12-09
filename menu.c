/**
 * Functions related to displaying and choosing from menu screens.
 * 
 * Author: Seerat Yasir
 * Last edited: 30-11-2023
 *  
*/

#include "globalvars.h"
#include "menuHeader.h"

int navigateMainScreen(int gameMode, int difficulty, int ai_mode) {
    display_clear();
    int option = 0;  

    while (btn1() == 0) {    
        if (btn4() == 1) {
            option++;
            option = option % 3;
            delay(200);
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
        playGame(gameMode, difficulty, ai_mode);
    } else if (option == 1) {
        delay(200);
        display_clear();
        chooseMode(gameMode, difficulty, ai_mode);
    } else if (option == 2) {
        delay(200);
        display_clear();
        highscore_menu();
    } 
}

void chooseMode(int gameMode, int difficulty, int ai_mode) {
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
                ai_mode++;
                ai_mode = ai_mode % 2;
                delay(250);
                display_clear();
            }
            
            display_string(1, 1, "AI game-mode: ");
            display_string(1, 13, "Interactive");
            display_string(1, 23, "Speed");

            if (ai_mode == 0) {  // light up right option by underlining it
                display_line(2, 30, 21);
            } else if (ai_mode == 1) {  
                display_line(2, 30, 31);                
            }
        }

        display_clear();
        delay(200);
        
        while (btn1() == 0) {
            if (btn4() == 1) {
                difficulty++;
                difficulty = difficulty % 3; 
                delay(250);
                display_clear();
            }

            if (ai_mode == 0) { // smart ai
                display_string(1, 1, "Difficulty level: ");
            } else {
                display_string(1, 1, "Speed level: "); // Unbeatable ai, speed round
            }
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

    delay(250);
    navigateMainScreen(gameMode,difficulty);
}

/* Clear display to imitate a black offline screen */
void displayEndScreen() {
    display_clear();
}

