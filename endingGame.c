/**
 * File containing different endings for the game modes and setting of a new highscore. 
 * Author: Seerat Yasir
 * Updated: 2023-11-26
*/

// Om inte det går att konvertera int till string, ändra till två strings o välj mellan de.
// Function to change int to String: ITOA (score, array, base)

#include "endingGameHeader.h"
#include "globalvars.h"
#include "menuHeader.h"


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
/* 
void endGameSingleplayer(char winner, int score) {
    display_string(13, 8, "Game over!"); // Adjust so it is displayed in the middle
    quicksleep(190000);
    display_clear();
    quicksleep(190000);
    
    if (strcmp(winner, "player") == 0) { // i.e. if winner == "player"
        display_string(5, 8, "Congratulations, you won against the AI!"); 
    } else {
        display_string(13, 8, "You lost :("); 
    }

    quicksleep(190000);
    display_string(13, 16, "Score: ");

    quicksleep(190000);
    display_clear();
    checkHighScore(score);
}


void checkHighScore(int score) {
    quicksleep(190000);

    if(score > highScoreList[9]) {
        display_string(5, 16, "Congratulations! You set a new high score!");
        quicksleep(190000);
        display_clear();
        quicksleep(190000);
        display_string(5, 8, "Enter your initials: ");
        
        // Get input for initials. Will change.
        char initials[3]; // Set size to how many chars we want
        scanf("%s", initials);

        setHighScore(initials, score);
        display_clear();
    }
}

// Correctly reference highScoreList if it is not set as a global var
void setHighScore(char initials[3], int score){
    int index = 0;

    // Find place where highscore fits
    for(int i = 9; i >= 0; i--) {
        if(score <= highScoreList[i]) {
            index = i-1;
            break;
        }
    }

    // Update highscore list by lowering highscores up to index one position down
    for(int i = 9; i >= index; i--) {
        highScoreList[i] = highScoreList[i-1];
    }

    highScoreList[index] = score; // Set new highscore
} 
 */
/*
Note: Right now, we are not working with an array of pointers. 
If we were, this would follow:
https://www.quora.com/How-can-I-update-an-element-in-an-array-using-C

If you are updating the value that the pointer points to:

You need to dereference the item to a value type, either
by using the * (dereference operator) directly, ot
assigning a local variable to the dereference value of the pointer.
You do not need to free the storage in this case as you are reusing the storage the pointer addresses.

Also check https://stackoverflow.com/questions/34844003/changing-array-inside-function-in-c
*/
