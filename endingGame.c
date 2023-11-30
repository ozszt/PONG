/**
 * File containing different endings for the game modes and setting of a new highscore. 
 * Author: Seerat Yasir
 * Updated: 2023-11-26
*/

// Om inte det går att konvertera int till string, ändra till två strings o välj mellan de.
// Function to change int to String: ITOA (score, array, base)

//#include "endingGameHeader.h"

void endGameMultiplayer(int player, int score) {
    char winnerText[50];
    char scoreToDisplay[50];
    sprintf(winnerText, "Player %d won!", player);  // sprintf stores string (and ints) on a char array. 
    sprintf(scoreToDisplay, "Score: %d", score);

    delay(300);
    display_string(x, 8, "Game over!");
    delay(500); // or quicksleep(500);
    display_clear();
    delay(300);

    display_string(x, 8, winnerText);
    delay(200);
    display_string(x, 16, scoreToDisplay);
    delay(1500);
    display_clear();

    checkHighScore(score);
}


void endGameSingleplayer(char winner, int score) {
    delay(300);
    display_string(x, 8, "Game over!");
    delay(500); // or quicksleep(500);
    display_clear();
    delay(300);

    if (strcmp(winner, "player") == 0) { // i.e. if winner == "player"
        display_string(x, 8, "Congratulations, you won against the AI!"); 
        delay(200);
        display_string(x, 16, "Score: ");
    } else {
        display_string(x, y, "You lost :("); 
    }

    delay(1500);
    display_clear();

    checkHighScore(score);
}


void checkHighScore(int score) {
    delay(500);

    if(score > highScoreList[9]) {
        display_string(x, y, "Congratulations! You set a new high score!");
        delay(300);
        display_string(x, y, "Enter your initials: ");
        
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
