/***
 * menu.c
 *  Functions related to displaying menu screens.
 *  
*/

#include "menuHeader.h"

/* void displayStartScreen() {

    loop = 1;
    // Volatile pointer to player mode and difficulty. Following are defaults
    gameMode = twoPlayer; 
    difficulty = easy;

    while(loop = 1) { // ensures that the buttons have a specific usage
        // Display options play, mode, highscores and exit. 
        // Om tid: display eventual moving backround
        // If sound is on: music sign on the upper right. If not: cross over sound

        // Navigate to right option (BTN4 increments count with 1, BTN3 with 1, count mod 3 gives option as 1, 2, 3 or 4 and is counted when select (BTN1) is pushed.  

        // Inputs: SW4, all BTNs
        // Output: LEDs flashing

        if (option = 1) { 
            playGame(gameMode, difficulty);
        }
        if (option = 2) { 
            gameModes();
        }
        if (option = 3) { 
            highScores();
        }
        if (option = 4) {
            loop = 0;
        }   
    }
}

void displayMainscreen(){

}*/

/* Clear display to imitate a black offline screen */
void displayEndScreen() {
    display_clear();
    display_update();
}