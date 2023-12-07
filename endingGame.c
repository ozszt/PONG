/**
 * File containing different endings for the game modes and setting of a new highscore. 
 * Author: Seerat Yasir
 * Updated: 2023-11-26
*/

// Om inte det går att konvertera int till string, ändra till två strings o välj mellan de.
// Function to change int to String: ITOA (score, array, base)

#include "globalvars.h"
#include "menuHeader.h"

void endGameMultiplayer(int player, int score);
void endGameSingleplayer(int winner, int score);


void endGameMultiplayer(int player, int score) {
    display_clear();
    char winnerText[50];
    char scoreToDisplay[50];

    sprintf(winnerText, "Player %d won!", player);  // sprintf stores string (and ints) on a char array. 
    sprintf(scoreToDisplay, "Score: %d", score);

    display_string(35, 16, "Game over!"); // Adjust so it is displayed in the middle
    delay(3000);

    display_clear();
    display_string(1, 1, winnerText);
    display_string(1, 12, scoreToDisplay);
    

    delay(3000);
    display_clear();
    check_score();
}

void endGameSingleplayer(int player, int score) {
    display_clear();
    char scoreToDisplay[50];

    display_string(35, 16, "Game over!"); // Adjust so it is displayed in the middle
    delay(2000);

    display_clear();
    if (player == 2) { 
        display_string(35, 16, "You lost :(");
    
        delay(2000);
        display_clear();
        display_string(1,1, "Try again?");

        while (1)
        {
            display_string(1,20,"BTN4: N  BTN1:Y");
            if (btn1() == 1)
            {
                delay(10);
                playGame(gameMode, difficulty);
            }

            if (btn4() == 1)
            {
                delay(10);
                navigateMainScreen(1,0);
            }
        }
    } 
    else {
        display_string(35,16,"You won!!"); 

        delay(2000);
        display_clear();
        sprintf(scoreToDisplay, "Score: %d", score);
        display_string(13, 16, "Score: ");

        delay(3000);
        check_score();
    }
}

